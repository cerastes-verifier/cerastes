# Auditor report 2 (re-read 2, bounded): the repair of report 1's issues, and the system fixture

Worktree `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/side-has-include`, uncommitted diff on `cfe85aa1`. `build/cerastes` is from 12:05:41 and is newer than every source it is built from (`macro_channel.cpp` 12:05:11, `verify_main.cpp` 12:00:46). Read-only; nothing in the repository was edited (this file is in the ignored `build/`).

## Answers

- **(a) Is a steered evaluation still accepted?** One route is left (issue 1): the operand written as plain text in the program's file, after a system header that ends with the bare operator name. It is a fail-open route, so blocking by your definition, but it needs a header shape no real header has. Both routes of report 1 are closed, and every variant I tried is refused.
- **(b) Does the option trust anything beyond the one compiled-in directory?** No.
- **(c) Can the repair refuse a real header's own evaluation?** No, for the libc++, glibc and clang headers here.

## Issue 1. BLOCKING by the stated definition, very low reach: an operand in the program's text with no macro

`src/backend/macro_channel.cpp:833-862` and `:901-908`.

- The check sees program influence only through invocation records. A literal operand written in the program's file has none.
- The front end reads the operand across the end of a file. If a system header's last token is the operator name, `(` `"file"` `)` come from the includer.
- The operator is then its own root at a system position, the run before it is empty, and nothing steers: accepted. The scan of written tokens (h) finds no operator in the program's files.

Reproducer (system header with no trailing tokens, then program):

```c
static int sys_tail =
__has_include
```
```c
#include <sysh_tail.h>
("d1.c");
```

Evidence:
- Record dump (gdb, `scripts/cerastes-fe.sh --c23 --sys_include=<scratch>/sysd`), `/tmp/claude-1000/s/002743981189/scratchpad/audit2/d1.c`: the front end accepts it and records one invocation, `1 parent 0 __has_include seq 3 col 1 end 4 8`. The name is in `sysh_tail.h` line 2; `end` is in `d1.c` line 2.
- **Not run** through `cerastes verify`: no fixture header has this shape, so the acceptance is derived from the dump and the code.

Reach: only in code, never in an `#if` (a directive ends at its line), and only for a header whose translation is incomplete on its own. I know of no such header.

Suggested repair: count an operator as steered when `in_verified_text(op->end)`. `end` is the original position of the `)`, so this adds no refusal for a system header's own evaluation. It needs the `EXTRA_SOURCE_POSITIONS_IN_IL` guard back, a fixture header and a pin.

## (a) What I ran against the repair

All with `--cerastes_verify_selftest=system_fixture --cerastes_verify_selftest=silicon_timeout`; files in `/tmp/claude-1000/s/002743981189/scratchpad/audit2/`.

Refused, exit 2 with the (l) error:

| Fixture header | Program's `PROGHDR` or other macro | File |
|---|---|---|
| `sysfix_has_operand.h` | `"nope.h"` (C23, C++20) | `v1.c` |
| same | `"nope.h") \|\| (0` (C23, C++20) | `v2.c` |
| same | `)` through a second macro `RP` | `v3.c` |
| same | `<stddef.h>) && (1` | `v4.c` |
| same | through two more macros | `v6.c` |
| same | `"nope.h") \|\| P(include)("nope2.h"` (both operators reported) | `v7.c` |
| same | `-DPROGHDR="nope.h"`, `-D'PROGHDR="nope.h") \|\| (0'`, `-D'PROGHDR=<stddef.h>) && (1'` | `v0.c` |
| `sysfix_has_alias.h` | `"nope.h") \|\| (0` (both modes), `<stddef.h>` | `v11.c`, `v11b.c` |
| `sysfix_has_args.h` | `"nope.h") \|\| (0` (both modes) | `v14.c` |
| `sysfix_has_param.h` | `"nope.h") \|\| (0` | `v16.c` |
| `sysfix_has_param.h` | `<stddef.h>`, the program also defining `SYSFIX_HAS(x) 1` first (the header's own definition replaces it) | `o9.c` |
| `sysfix_has_own.h` | `#define stddef nope`, `#define h hh` | `o1.c`, `o2.c` |
| same | `PROGFLAG` forms the operator by pasting | `o3.c` |
| `sysfix_has_wrapper.h` | wrapper used in code (both modes) | `o11.c` |
| `sysfix_has_alias.h` | included inside a program macro's arguments | `o13.c` |

- The command-line refusals have no position and now name the macro.
- Report 1's probes on real headers, rerun (files in `/tmp/claude-1000/s/002743981189/scratchpad/audit/`): LLVM's `TargetPassRegistry.inc` with the program's macro supplying the `)` now gets the (l) error (`l4.c`, `l6.c`; `l3.c` and the command-line `l5.c` as before). `a3.c` (glibc `<features.h>`), `s1.cpp` and `s2.cpp` (libstdc++'s TBB macro), `i1.c`, `i2.c` and `c5.c` are refused as before.
- The seven `lit_reject_has_include_sys_*.c` pins are refused at their `expect:` line in both modes. `lit_has_include_sys_own.c` and its `_wrong` twin pass every check before the prover in both modes.

Accepted, correctly (exit 3, "Silicon did not finish"):
- `o0.c`: the own header with `PROGFLAG 1`.
- `o6.c`, `o7.c`, `o8.c`, `o14.c`: the program defines or redefines `SYSFIX_OWN_HAS` or `SYSFIX_OWN_HEADER`, and the header's own `#define` replaces it before use. `o7.c` shows by an `#error` that the system definition is the one in effect.
- `o12.c`: the own header inside a program macro's arguments (both modes).

Front-end errors, as they should be: `v0.c` with no `PROGHDR`, `o4.c`, `o10.c` (an unterminated capture of the header's line).

By reading:
- The lookahead for a function-like macro's `(` tests the raw character and expands nothing (`third_party/edg/src/macro.c:2385-2433`), so no program record can precede a root it belongs to.
- A redefinition that differs gets a new IL entry at its own position (`macro.c:10000-10003`, `10097-10102`), so a program cannot keep a system macro's position for its own replacement text.
- `__has_embed`: `d3.c` dump shows the same record order as `__has_include` (`PROGHDR` before the operator; a program macro after the `)` or before the name is outside the run). No fixture header uses it, so this is not run in verify mode.

## (b) The option

`src/driver/verify_main.cpp:262-265`, `:558-568`, `:724-727`.

- **Path**: only `CERASTES_TOOL_SYSTEM_FIXTURE_DIR`, a compile-time string (`build/cmake/src/driver/tool_paths.h:31`), made canonical. The driver sources read no environment variable for it.
- **Command line**: `…=system_fixture=<dir>` and `…=system_fixture,library_fixture` are refused as unknown hooks.
- **Environment**: `SYSTEM_FIXTURE_DIR`, `CERASTES_TOOL_SYSTEM_FIXTURE_DIR` and `CERASTES_SYSTEM_FIXTURE_DIR` set to a scratch directory change nothing (`b5.c`).
- **`-I`**: the user's `-I` directories come after every system directory (`verify_main.cpp:645-648`). With `-Imine` holding a header of the same name, the fixture's header is the one read. `-I<fixture>` without the option makes the fixture program text, and (h) refuses its operators. `-I<fixture>` with the option draws the front end's command-line warning #1819-D and changes nothing else.
- **Symlinks**: classification is by canonical path. A scratch symlink to the fixture directory or to a fixture header resolves to the fixture's own file (`b3.c`, `fxlink`); without the option the same file is program text. A link inside the fixture pointing out would resolve outside and not be system (by reading `is_system_file`; I could not create one).
- **Primary file**: a fixture header as the primary file is refused ("is a system file"), given directly, through the symlinked directory, or through the symlinked file.
- **Without the option**: `<sysfix_has_own.h>` is not found (`b1.c`).
- The success line names the option (`verify_main.cpp:835-839`, `src/driver/pipeline.cpp:103`); read, not run, since I did not run Silicon.

## (c) Real headers

- **Runs**: one unit per header, `#include <cerastes.h>` plus the header, no (l) or (h) error in any, all exit 3 at the prover hook.
  - C23 (33): `stdlib.h stddef.h limits.h stdbool.h string.h assert.h stdio.h stdint.h time.h math.h sys/wait.h regex.h paths.h sys/stat.h unistd.h pthread.h inttypes.h errno.h ctype.h wchar.h signal.h fcntl.h sched.h stdarg.h float.h locale.h setjmp.h stdatomic.h threads.h sys/types.h sys/socket.h sys/mman.h dirent.h`.
  - C++20 (45): `cstring concepts cstddef cstdlib array type_traits vector string utility new cstdio variant unordered_map tuple thread string_view sstream span set regex ranges random optional numeric mutex memory map limits iostream functional fstream version atomic filesystem chrono algorithm bit format cmath stdlib.h stdio.h string.h stdint.h sys/stat.h math.h`.
- Report 1's controls still pass: `s0.cpp` (libstdc++'s `c++config.h`, whose own operator is nested in its own macro), `s3.cpp`, `a3b.c` and `a4.c` are accepted.
- **Why it holds**: a gdb count over two large units (`big.cpp`: `<string> <vector> <cstdlib> <stdio.h>`, 101732 records, 38 operators; `big.c`: seven C headers, 7410 records, 8 operators) finds every operator its own root and no root without a position. A grep of the driver's four system directories finds no operator with a macro operand except LLVM's `TargetPassRegistry.inc`. For an own-root operator with a literal operand the run is empty, so the repair cannot steer it.
- **The one refusal of a header's own evaluation I could produce** needs the program to write the header's own `#define` first: `o15.c` defines `SYSFIX_OWN_HEADER <stddef.h>` before the fixture header does. The front end discards the header's identical definition (`macro.c:9940-9947`), so the macro in the operand is the program's. Fail-closed and caused by the program.

## Notes

1. **A front-end hang, not from this diff.** `__has_embed("f" limit(LIM))` with `LIM` a macro never returns:
   ```c
   #define LIM 1
   #if __has_embed("min_e.c" limit(LIM))
   int a = 1;
   #endif
   ```
   - `timeout 10 scripts/cerastes-fe.sh --c23 min_e.c` exits 124; with `limit(1)` it exits 0. `cerastes verify t_e2.c` ran 25 s until I stopped it; under gdb it ran 300 s without reaching `back_end`, at a steady 21 MB.
   - No verdict, so not fail-open, but it is an evaluation of one of the three operators that is neither refused nor reported. A pasted form would reach it the same way (derived).
   - Not determined: whether unmodified upstream has it (the stock `cpfe` would settle that), and whether the other embed parameters do it too. I did not chase it.
2. The record's "accepted only when it is a system file's own" has issue 1 as a counterexample until that is closed.
3. The option is accepted on any `cerastes verify` command line, like the other self-test options. Its trust rests on a compiled-in absolute path of the build tree, the same model as `library_fixture`, `include/cerastes.h` and vlibc.

## Not reproduced

- Issue 1 end to end (no fixture header of that shape).
- `scripts/run_tests.py`, `scripts/test_run_tests.py`, the doc build, `check.sh`.
- The `verified` and `postcondition` verdicts of the prover tests (Silicon not run).
- The "accepted before" statements in the new pins (the earlier binary is gone).
