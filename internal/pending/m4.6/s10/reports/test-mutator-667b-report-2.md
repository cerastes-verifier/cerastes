# test-mutator-667b report 2: job 2 done (re-registered limit pin, closed-gate must-verify, two group H pins); waiting for your word for the c5 runner

**Outcome:** all four items written, `python3 scripts/run_tests.py --check-headers` green (11003 of 11003, 0 orphan goldens). No `run_tests.py` runner started.
c5 is frozen (`frozen/c5/README`, built 21:12Z); I probed the new files on it with the no-Silicon hook only (`--cerastes_verify_selftest=silicon_timeout`,
one at a time, 7 probes), and ran the must-verify for real once per mode on c4 (Silicon, in the foreground; c4 has no gate and no group H, so it only
shows the program verifies). Job 1 (report 1): no predicted flip.

## Files [R]
1. **Moved** `tests/scalar/config_paste_one_letter_names.c` -> `tests/scalar/negative/config_read_paste_one_letter_names.c` (old removed with `rm`; a copy of the
   old text is in `$S/test-mutator-667b/old/`). `rejected cerastes-config_macro_read @ L10` + `native-ok`, `mode: c23, c++20`, `twin:` the new must-verify. Same
   program as before (parameters `u`, `n`, locals `i`, `x`, `l`, a `CAT` used on `1`, `0`). The header says: a listed limit (record 0011 item 4 "Fail
   closed"), why L10 (my reading: the earliest piece, `u` and `n`, the parameters on L10; `unix` and `linux` both report there, one error per line), the
   pin's `Pins:` line names the limit and says lifting it is M8's.
   **c5 probe [R]:** `error #cerastes-config_macro_read` at line 10, "the macro "linux" can be formed here ... from the identifiers "l", "i", "n", "u", "x"",
   caret on `u`/`n` of the parameter list, 1 error, both modes. My L10 reading matches.
2. **New must-verify** `tests/scalar/config_no_paste_one_letter_names.c`: `verified` + `native-ok`, both modes, `twin-exempt` (as the old one). Identifiers `u`, `n`,
   `i`, `x`, `l`, `f`, `add` (`add` and `f` are functions, `f` calls `add`); no `##`/`%:%:` anywhere (not in comments either), only `<cerastes.h>`, which holds none
   (`grep '##\|%:%:' include/cerastes.h`: empty). c4 (real Silicon): verified (2 functions) in both modes. c5 hook probe: passes every gate in both modes (the hook's
   "Silicon did not finish within 0 seconds" is the expected end).
3. **Group H pin, C:** `tests/scalar/negative/config_read_float_snan.c`: `#include <float.h>` then `#ifdef DBL_SNAN` at L9; `rejected ... @ L9`, `native-ok`, both modes,
   no `platform:` (a direct read is refused on every platform), `twin: tests/scalar/config_own_macro_ifdef.c`. c5 probe: error at line 9 on the name, 1 error, both modes.
4. **Group H pin, C++:** `tests/annotations/negative/config_read_cpp_isascii.cpp`: `#include <cctype>`, `return isascii(c) ? 1 : 0;` at L13; `rejected ... @ L13`,
   `mode: c++20`, `twin: tests/annotations/config_own_macro_cpp.cpp`. c5 probe: error at line 13 on `isascii`, 1 error. (The encoder did not stop on the undeclared-contract call first.)
5. **Re-pointed** `twin:` of `tests/scalar/negative/config_read_paste_{linux_if,unix_if,unix_code}.c` from the moved file to the new must-verify (they pointed at a
   file that is now a rejected test: the harness refuses a rejected twin target; `--check-headers` green). No `expect:` line of an existing test touched.
6. `config_read_paste_defined_operator_linux.c` left as is (item 5: linux is a formed-name target again): c5 probe not run for it (all five report-5 pins and the other
   existing config pins are for the runner).

## One nit for edg-backend [R]
The message for `isascii` ends "... your build's compiler or C++ library brings its own headers (<float.h>, <tgmath.h>, libstdc++), which define it differently": the
same text for every group (here the name is glibc's `<ctype.h>`'s). Not a test matter (the harness checks the tag and the line); say if you want the text per group.

## For the c5 run
`$S/test-mutator-667b/files.txt`: 75 files (every new or changed `.c`/`.cpp` under `tests/` and the doc examples of this item, git status), one runner on
`frozen/c5` through `python3 $S/tools/wrap_run_tests.py $S/frozen/c5 -j 3 $(cat $S/test-mutator-667b/files.txt)`. Predictions the run decides (from job 1 and the
c5 probes): the 15 gate-open files with a formed name behave as written; nothing else is predicted to change. Not run: the five report-5 pins on c5, and everything else in the list.
No process of mine is running.
