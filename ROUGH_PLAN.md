# TinyVM, revised: a learn-C-while-building roadmap

## Context
Sprint lane, solo, C, standard library only, 300 counted lines at most. The project is TinyVM, a host-run virtual microcontroller. The first plan moved too fast for someone new to C, so this revision adds a learning path, a minimum viable VM first, and fallback points for the 72-hour window. The approved action is to overwrite `/home/rbj/Documents/Projects/hackathons/codeolympics/ROUGH_PLAN.md` with this plan. That file is the only thing to write now, with no project code.

## Rules that stay fixed
- Sprint lane, solo, C, standard library only, 300 counted lines at most (check with `sprint_count.py`).
- TinyVM is the project. The ESP32 demo is optional and comes last.
- **No project code or scaffolding before kickoff** (18 Dec 18:00 UTC). Before kickoff you may study C, but don't start `tinyvm.c`, the Makefile or the repo. Keep exercises in a separate folder outside the repo, for example `~/c-practice/`. They are throwaway code and never go in the submission.

## Phase 0: before kickoff (about 2–3 hours, outside the repo)
Compile each exercise with `gcc -Wall -Wextra -o x x.c`.

| Topic | Exercise to confirm understanding |
|---|---|
| `main`, `printf`, variables, `int` / `unsigned char` / `uint8_t` | Print the sum and product of two numbers |
| Operators, `if` / `else` | Print whether a number is even or odd, and clamp a number to 0–255 |
| `for` / `while` loops | Print 1–10, and sum 1–100 |
| Functions | Write `int add(int a, int b)` and call it |
| Arrays and `char` strings | Fill an array of 8 numbers and print it. Print a string character by character. |
| `switch` | Print the name of a number 0–3 |

**Pass check:** you can write a loop over an array from memory, without copying. If you cannot, repeat that topic before moving on.

**If kickoff has already passed:** do the Phase 0 exercises in the first 2–3 hours of the window. The 72 hours still allow it.

**Status (19 Dec):** Phase 0 is complete (exercises 01–07 in `~/c-practice/`). Kickoff (18 Dec 18:00 UTC) has passed, so the build window is open and the deadline is 21 Dec 18:00 UTC. Next: Phase 1a. First step is `git init` in `/home/rbj/Documents/Projects/hackathons/codeolympics`, add `sprint_count.py` (download from the brief, saved earlier at the scratchpad `dl/` folder, but re-download to the repo), then write `tinyvm.c` with a hard-coded program.

## Phase 1: the minimum viable VM (hours 0–10)
New C concepts, each introduced only when needed:
- `uint8_t` and `<stdint.h>`.
- A **`switch` inside a loop**: this is the whole VM.
- **Arrays as memory**: `uint8_t prog[256]`, `uint8_t reg[4]`.
- **Bitwise `^`, `&`, `|`**: introduced when you build XOR.
- **`enum`** for opcode names.
- **Command-line arguments** (`argc`, `argv`) and **reading a file** with `fopen` / `fread` / `fclose`: introduced in 1d.

Build in this order, and commit after each step that works:
1. **1a.** Hard-code a tiny program in an array. Support `LDI`, `ADD`, `PRINT` (temporary, prints a register) and `HALT`. Run it and check the output.
2. **1b.** Add `SUB`, `XOR`, `JMP` and `JZ`, and a **cycle limit** that stops infinite loops.
3. **1c.** Bounds checks (PC and addresses) with a clear error message and nonzero exit code.
4. **1d.** Load the program from a file, not an array: a text file of numbers, one instruction per line (no assembler yet). Run `./tinyvm examples/blink.txt`.
5. **1e. Simulated GPIO and `WAIT` (blink).** Add `GPIO_WRITE` and `WAIT`, and print each pin change with its time. **Blink works, with a trace flag, and this is a submittable project.**

**Milestone 1 (target: end of hour 10):** blink runs from a file, hostile-input checks exist, README has run commands. Estimated 120–150 counted lines.

## Phase 2: the assembler and the rest of the instruction set (hours 10–36)
New concepts, in this order:
- **String functions** (`strcmp`, `strtok`, `sscanf`, `fgets`): needed to read text assembly.
- **`struct`** for an instruction or a label-table entry.
- **Two passes** over the file for labels.
- **Pointers**: introduce them only when a function must modify the caller's variable. First learn them in a small exercise (swap two ints), then use them.

Steps (each ends working and committed):
1. **2a. Text assembler for the Phase 1 instruction set.** `LDI r1, 5`, `ADD`, `JMP label`. The numeric format from 1d stays as a **fallback** if this slips.
2. **2b. Labels** (two passes), plus error messages with line numbers.
3. **2c. Remaining instructions:** `AND`, `OR`, `PUSH`, `POP`, `STORE`, `READ`, `GPIO_READ`, `UART`.
4. **2d. Examples:** PWM fade, UART text, checksum.

**Milestone 2 (target: end of hour 36):** all four examples run from `.asm` files. Estimated 220–260 counted lines.

## Phase 3: tests, hardening, README (hours 36–60)
- `tests/run.sh`: runs the examples and compares output. It also runs hostile inputs: empty file, unknown mnemonic, bad register, undefined label, out-of-range address, stack overflow or underflow, an infinite loop, and a missing file.
- Fix any crash with a debugger or `-fsanitize=address,undefined`.
- Count lines. Trim to 300 or less with some headroom, without making the code unreadable.
- README: discipline, `make` and `make test`, design decisions, edge cases covered and not covered, AI tool usage, team (solo, registered email).
- Record a short demo video or terminal recording.

## Phase 4: buffer and optional extras (hours 60–72)
- **Safety buffer:** the last 6 hours are for submission, not new features. Submit by hour 66 if possible, then keep improving until the deadline, since you can resubmit.
- **Optional, only if everything above is done:** ESP32 demo (run the same logic on the board for a video), a trace-format improvement, or extra example programs.

## Essential vs optional

| Essential for a valid submission | Optional |
|---|---|
| Registers, memory, fetch/execute loop | `MOV` |
| `LDI`, `ADD`, `SUB`, `XOR`, `JMP`, `JZ`, `HALT` | `AND`, `OR` if lines run short |
| Cycle limit, bounds checks, error messages | Stack (`PUSH`, `POP`) |
| GPIO output and `WAIT` (blink) | `GPIO_READ`, UART, `STORE` / `READ` |
| Load program from file | PWM fade, checksum examples |
| Tests and README, line count ≤ 300 | Text assembler (numeric format is the fallback), labels, ESP32 demo |

## Fallback points
- **Hour 10 not reached:** drop the cycle limit's separate flag, keep the VM hard-coded to blink, and reduce the instruction set to 7. Submit blink alone.
- **Assembler not working by hour 36:** keep the numeric program format, ship the VM with blink and a simple second example, and spend the saved time on tests.
- **Over 300 lines:** remove optional instructions first, then unify repeated code. The instruction set is adjustable.
- **Stuck on a C error (segfault, pointer bug):** build with `-g -fsanitize=address`, and ask for an explanation of the error rather than a rewrite. You must be able to explain every line, as the AI rule requires.

## Learning checkpoints (explain it to confirm)
After each milestone, explain in a few sentences how the VM loop works, what `uint8_t` wraps around to, and what a bounds check protects against. If you can't, pause and go through it before adding more.

## Verification (unchanged)
- `python3 sprint_count.py` shows 300 or less.
- `make test` passes, including under ASan/UBSan.
- A fresh `git clone` in a temp dir follows the README and runs blink.
- Before submitting: register on the Tally form, make the repo public (check in a private window), add the demo link, and confirm no secrets are committed.
