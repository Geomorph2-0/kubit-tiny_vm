# TinyVM

A tiny virtual microcontroller written in C. It runs on a normal computer, with no hardware needed. It has
4 registers, 256 bytes of memory, simulated GPIO pins and a simulated clock. Programs are plain text files of
numbers. Code Olympics Winter 2026, Sprint lane, solo, C, standard library only.

**Why it exists:** a safe place to learn and test embedded-style programs (set a pin, wait, loop) without a board,
with a trace that shows every instruction as it runs.

## Build and run

Needs `gcc` and nothing else.

```
gcc -Wall -Wextra -o tinyvm tinyvm.c
./tinyvm examples/countdown.txt
./tinyvm --trace examples/blink.txt
```

Usage: `./tinyvm [--trace] program.txt`

## What it simulates

| Part | Detail |
|---|---|
| Registers | `r0` to `r3`, 8-bit, arithmetic wraps around at 256 |
| Memory | 256 bytes. The program is loaded at address 0. Unused memory is 0, which is `HALT` |
| Pins | 8 GPIO pins (0 to 7), stored as the 8 bits of one byte |
| Clock | a counter (`tick`) that only `WAIT` advances. Nothing really sleeps, so runs are instant |
| Limit | at most 1000 instructions per run, so an endless loop stops with an error |

## Instruction set

Opcodes are the numbers you write in the program file.

| Opcode | Instruction | Bytes | Meaning |
|---|---|---|---|
| 0 | `HALT` | 1 | stop, exit code 0 |
| 1 | `LDI r v` | 3 | `r = v` |
| 2 | `ADD a b` | 3 | `a = a + b` (registers) |
| 3 | `PRINT r` | 2 | print the value of register `r` |
| 4 | `JMP addr` | 2 | jump to address `addr` (absolute) |
| 5 | `SUB a b` | 3 | `a = a - b` |
| 6 | `XOR a b` | 3 | `a = a ^ b` |
| 7 | `JZ r addr` | 3 | jump to `addr` if `r` is 0, otherwise continue |
| 8 | `GPIO_WRITE pin r` | 3 | set pin `pin` (0 to 7) to 1 if `r` is not 0, otherwise to 0 |
| 9 | `WAIT n` | 2 | advance the clock by `n` ticks |

## Program files

A program file is whitespace-separated decimal numbers, 0 to 255, at most 256 of them. Line breaks and spacing
are free, so lines can group the numbers of one instruction. `examples/countdown.txt`:

```
1 0 3      LDI r0 3
1 1 1      LDI r1 1
3 0        PRINT r0
5 0 1      SUB r0 r1
7 0 16     JZ r0 16  (jump to HALT when r0 reaches 0)
4 6        JMP 6     (back to PRINT)
0          HALT
```

The text after the numbers is for the reader here; in the real file the numbers are all there is.
It prints `3`, `2`, `1`.

`examples/blink.txt` turns pin 0 on, waits 5 ticks, turns it off and waits 5 more:

```
$ ./tinyvm examples/blink.txt
t=0 pin0=1
t=5 pin0=0
```

A pin change prints `t=<tick> pin<n>=<0|1>`. Writing a value the pin already has prints nothing.

## Trace

`--trace` prints one line per instruction to **stderr**, just before it runs: the program counter, the opcode
number and name, and all four registers. Program output stays on stdout, so the two can be separated:

```
$ ./tinyvm --trace examples/blink.txt 2>/dev/null     # program output only
$ ./tinyvm --trace examples/blink.txt 2>trace.txt     # trace to a file
```

## Errors

Every error goes to stderr and exits with code 1. Checks include:

- wrong command-line arguments, a missing or unreadable file
- an empty file, a file with text that is not a number, a value outside 0 to 255, more than 256 numbers
- a register above 3 or a pin above 7
- an unknown opcode, or the program counter running past the end of memory
- more than 1000 executed instructions (an endless loop)

## Design decisions

- **Numbers, not an assembler.** Program files are raw opcodes. A text assembler with labels was left out to
  stay inside the 300-line Sprint limit and to keep the core small and testable.
- **Absolute jumps.** `JMP` and `JZ` take an address, not an offset.
- **Bounded runs.** A fixed instruction limit stops runaway programs. Examples that repeat use a counted loop.
- **Pins as bits.** The 8 pins are one byte, set and cleared with `|` and `& ~`.
- **Trace on stderr.** So tests can compare program output exactly.

## Not done / limits

- No assembler, labels, stack, `PUSH`/`POP`, `STORE`/`READ`, input pins, UART or hardware demo.
- The instruction limit (1000) is fixed and cannot be changed from the command line.
- Behaviour on other platforms than Linux/gcc was not tested.

## Testing

<!-- TODO (after tests exist): replace with `make test` and what it covers. -->
Tests are being added: a script that runs every example and the error cases above, and checks output and exit
codes, plus a build with `-fsanitize=address,undefined`.

## Line count

Counted with the contest's `sprint_count.py`: see the script output for the current figure (limit 300).

## AI usage

An AI assistant (Claude) was used as a tutor and reviewer while this project was built: it explained C concepts,
proposed instruction specs and test programs, reviewed code the author pasted, and pointed out bugs (for example
a wrong format specifier, a missing `pc` increment, and `|` used where `& ~` was needed). The author wrote the
code in `tinyvm.c` and made all commits.

<!-- TODO: demo link here once recorded. -->
