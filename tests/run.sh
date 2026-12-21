#!/bin/sh
# Runs every example and every error case, checking output and exit codes.
# Usage, from the repo root: sh tests/run.sh
cd "$(dirname "$0")/.." || exit 1
gcc -Wall -Wextra -o tinyvm tinyvm.c || { echo "build failed"; exit 1; }

pass=0; fail=0
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT

# check NAME EXPECTED_EXIT EXPECTED_STDOUT ARGS...
check() {
    name=$1; want_code=$2; want_out=$3; shift 3
    out=$(./tinyvm "$@" 2>/dev/null); code=$?
    if [ "$code" = "$want_code" ] && [ "$out" = "$want_out" ]; then
        pass=$((pass + 1)); echo "ok    $name"
    else
        fail=$((fail + 1)); echo "FAIL  $name (exit $code, output: $out)"
    fi
}

# bad FILE_CONTENT NAME: a program that must be rejected with exit code 1
bad() {
    printf '%s' "$1" > "$tmp/p.txt"
    check "$2" 1 "" "$tmp/p.txt"
}

nl='
'
check "blink"          0 "t=0 pin0=1${nl}t=5 pin0=0"                   examples/blink.txt
check "blink_loop"     0 "t=0 pin0=1${nl}t=5 pin0=0${nl}t=10 pin0=1"   examples/blink_loop.txt
check "countdown"      0 "3${nl}2${nl}1"                               examples/countdown.txt
check "trace keeps stdout the same" 0 "3${nl}2${nl}1"                  --trace examples/countdown.txt
check "empty file"     1 ""                                            examples/empty.txt
check "no arguments"   1 ""
check "missing file"   1 ""                                            does_not_exist.txt
check "extra args"     1 ""                                            a b c

printf '1 0 250 1 1 10 2 0 1 3 0 0' > "$tmp/w.txt"
check "ADD wraps 250+10 to 4" 0 "4" "$tmp/w.txt"

bad "hello"         "text in file"
bad "1 0 300"       "value above 255"
bad "1 9 1 0"       "register above r3"
bad "1 0 1 8 9 0 0" "pin above 7"
bad "42 0"          "unknown opcode"
bad "4 0"           "endless loop hits cycle limit"
bad "4 254"         "jump past end of memory"
printf '0 %.0s' $(seq 1 257) > "$tmp/big.txt"
check "more than 256 numbers" 1 "" "$tmp/big.txt"

echo "$pass passed, $fail failed"
[ "$fail" = 0 ]
