# TinyVM - Code Olympics Winter 2026 Sprint lane.

A tiny virtual microcontroller written in C. It runs on a normal computer, with no hardware needed. It has 4 registers, 256 bytes of memory, simulated GPIO pins and a simulated clock. Programs are plain text files of numbers.

**Why it exists:** a safe place to learn and test embedded-style programs (set a pin, wait, loop) without a board, with a trace that shows every instruction as it runs.

## Build and run

Needs `gcc` and nothing else.

```
git clone https://github.com/Geomorph2-0/kubit-tiny_vm
cd kubit-tiny_vm
gcc -Wall -Wextra -o tinyvm tinyvm.c
./tinyvm examples/blink.txt
```

Expected output:

```
t=0 pin0=1
t=5 pin0=0
```

Usage: `./tinyvm [--trace] program.txt`

## Demo

([Video link here.](https://drive.google.com/file/d/1NdSKpSFH8DcNwLZ4_XGHAgAcWxaTue5s/view?usp=drive_link))

## Examples

| File                        | What it does                                | Output                                          |
| --------------------------- | ------------------------------------------- | ----------------------------------------------- |
| `examples/blink.txt`      | Turns pin 0 on, waits 5 ticks, turns it off | `t=0 pin0=1`, `t=5 pin0=0`                  |
| `examples/blink_loop.txt` | Toggles pin 0 in a counted loop             | `t=0 pin0=1`, `t=5 pin0=0`, `t=10 pin0=1` |
| `examples/countdown.txt`  | Counts down from 3 with a loop and `JZ`   | `3`, `2`, `1`                             |
| `examples/empty.txt`      | An empty file, to show the error            | `error: empty program`                        |

## What it simulates

| Part      | Detail                                                                                       |
| --------- | -------------------------------------------------------------------------------------------- |
| Registers | `r0` to `r3`, 8-bit, arithmetic wraps around at 256 (250 + 10 gives 4)                   |
| Memory    | 256 bytes. The program is loaded at address 0. Unused memory is 0, which is `HALT`         |
| Pins      | 8 GPIO pins (0 to 7), stored as the 8 bits of one byte                                       |
| Clock     | a counter (`tick`) that only `WAIT` advances. Nothing really sleeps, so runs are instant |
| Limit     | at most 1000 instructions per run, so an endless loop stops with an error                    |

## Instruction set

Opcodes are the numbers you write in the program file.

| Opcode | Instruction          | Bytes | Meaning                                                         |
| ------ | -------------------- | ----- | --------------------------------------------------------------- |
| 0      | `HALT`             | 1     | stop, exit code 0                                               |
| 1      | `LDI r v`          | 3     | `r = v`                                                       |
| 2      | `ADD a b`          | 3     | `a = a + b` (registers)                                       |
| 3      | `PRINT r`          | 2     | print the value of register `r`                               |
| 4      | `JMP addr`         | 2     | jump to address `addr` (absolute)                             |
| 5      | `SUB a b`          | 3     | `a = a - b`                                                   |
| 6      | `XOR a b`          | 3     | `a = a ^ b`                                                   |
| 7      | `JZ r addr`        | 3     | jump to `addr` if `r` is 0, otherwise continue              |
| 8      | `GPIO_WRITE pin r` | 3     | set pin `pin` (0 to 7) to 1 if `r` is not 0, otherwise to 0 |
| 9      | `WAIT n`           | 2     | advance the clock by `n` ticks                                |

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

A pin change prints `t=<tick> pin<n>=<0|1>`. Writing a value the pin already has prints nothing, so the output
reads like a logic analyser trace.

## Trace

`--trace` prints one line per instruction to **stderr**, just before it runs: the program counter, the opcode
number and name, and all four registers. Program output stays on stdout, so the two can be separated:

```
$ ./tinyvm --trace examples/blink.txt 2>/dev/null     # program output only
$ ./tinyvm --trace examples/blink.txt 2>trace.txt     # trace to a file
```

## Errors

Every bad input stops with a clear message on stderr and exit code 1, never a crash. Checks include:

- wrong command-line arguments, a missing or unreadable file
- an empty file, a file with text that is not a number, a value outside 0 to 255, more than 256 numbers
- a register above 3 or a pin above 7
- an unknown opcode, or the program counter running past the end of memory
- more than 1000 executed instructions (an endless loop)

## Design decisions

- **The whole VM is one `switch` inside a loop.** Each case runs one instruction and moves the program counter
  on, which keeps it small and easy to follow.
- **Numbers, not an assembler.** Program files are raw opcodes. A text assembler with labels was left out to
  stay inside the 300-line Sprint limit and to keep the core small and testable.
- **Time is simulated, not slept.** `WAIT` adds to a tick counter, so a blink runs instantly and its output is
  the same on every run, which makes it easy to check.
- **Absolute jumps.** `JMP` and `JZ` take an address, not an offset.
- **Bounded runs.** A fixed instruction limit stops runaway programs. Examples that repeat use a counted loop.
- **Pins as bits.** The 8 pins are one byte, set and cleared with `|` and `& ~`.
- **Trace on stderr.** So tests can compare program output exactly.

## Not done / limits

- No assembler, labels, stack, `PUSH`/`POP`, `STORE`/`READ`, input pins, UART or hardware demo.
- The `.txt` program files can't hold comments: any text that isn't a number is rejected.
- A jump into the middle of an instruction runs its operands as opcodes.
- The instruction limit (1000) is fixed and cannot be changed from the command line.
- No automated test script yet; the examples and error cases above were checked by hand.
- Behaviour on other platforms than Linux/gcc was not tested.

## Testing

One command builds the VM and runs every example and error case, checking output and exit codes:

```
sh tests/run.sh
```

It runs 17 checks, including ADD wrapping 250 + 10 to 4, the cycle limit, and a program longer than 256 numbers.

## Line count

`python3 sprint_count.py` counts 63 of the 300 allowed lines.

## AI usage

An AI assistant (Claude) was used as a tutor and reviewer while this project was built: it explained C concepts, proposed instruction specs and test programs, reviewed code the author pasted, and pointed out bugs (for example a wrong format specifier, a missing `pc` increment, and `|` used where `& ~` was needed). It also generated the `ROUGH_PLAN.md`, `README.md` and `tests/run.sh` files. The author wrote the code in   `tinyvm.c` and made all commits.

## A Note From Me

I'm focused on hardware and embedded systems, and I was trying to learn embedded firmware development. I'm new to C, and this project was a good way for me to really break the ice. I would have loved it to be complete and even run it on hardware, but this is what I was able to do in 3 days. It was fun. Mindwracking, but fun.

Thanks.
