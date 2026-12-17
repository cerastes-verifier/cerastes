# test-mutator-sys report 2 (phase 2: the tests in m4.6, run on frozen/sys2)

Outcome: GREEN on frozen/sys2 (`build/cerastes` cmp-equal to `build/m4.6/s4/frozen/sys2/cerastes`, checked before the last batch) [R].
Nothing committed. No process of mine is left (`ps` shows no run_tests/test_run_tests/java/z3 of mine).

## Results [R, logs in build/m4.6/s4/test-mutator-sys/runs/]
- run_tests.py -j 4 over every sysroute test (14 negative + 2 positive + the two new linemarker tests) and the two doc examples, once each:
  **50 passed, 0 failed, 0 skipped, native-ok clang 6 / GCC 6, 13 s** (`sysroute3.log`; earlier identical runs `sysroute2.log`, and `sysroute.log` on frozen/sys, 46 passed, before the linemarker tests).
- `python3 scripts/test_run_tests.py` in full on sys2: **Ran 1435 tests in 778 s, OK (skipped=1)**, 12m59s wall (`unit3.log`); includes SystemIncludeRouteTests
  (3 cases + the vadefs `#include_next` case, c23 and c++20). A first full run on frozen/sys and a second on a just-replaced binary were stopped (process group killed, ps checked) and do not count.
- `run_tests.py --check-headers`: 9987 of 9987 headers ok, 0 orphan goldens, 1 skipped.
- `python3 scripts/check_doc_examples.py`: OK: 29 pages, 551 source blocks, 552 example includes, 498 examples, 0 problems.
- `scripts/build_docs.sh`: rc 0 (`docs.log`). `check_doc_examples.py --html build/doc`: OK: 30 html files, 551 code blocks, 0 problems.

## Changes since report 1
- 27 files copied from sys-wt into m4.6 (same paths); class `SystemIncludeRouteTests` merged at the end of scripts/test_run_tests.py (the file's only diff against HEAD is that class).
- **Question 160 correction (SF1):** `tests/scalar/negative/sysroute_twice.c` expect L8/L9 -> **L9/L10**; reason written in its `Pre-registered` line (my generator counted the two `expect:` lines as one header line). No other new test's line moved. gen.py is fixed but must not be rerun (the hand correction would be lost).
- **SF2:** new case `test_a_program_file_that_a_real_system_header_includes_is_refused` (clang's `<vadefs.h>` does `#include_next`, finds the program's shadow `vadefs.h` through `-I`; refused at the primary's line 1, one error; twin: same `-I`, program includes `<stddef.h>`, accepted). Passes on sys2 in both modes.
- **Doc examples (coordinator's request):** `doc/.../verifying/headers/system_route.h` is deleted. The helper-header rule makes a header in tests/scalar/headers an orphan unless a test of that area includes it by quotes, so a moved `system_route.h` failed `--check-headers` ("orphan helper header"); the two examples now use the existing `tests/scalar/headers/sysroute_free.h` (`sysroute_inc` instead of `limited_next`; the page text names no function). rejected: `#include <../tests/scalar/headers/sysroute_free.h>`, still at L10 (comment shortened to two lines, expect unchanged); fixed: `#include "../../../../../tests/scalar/headers/sysroute_free.h"`.
- **New tests from audit SYS2 S1:** `tests/scalar/negative/sysroute_linemarker_pair.c` (c23, c++20): `rejected cerastes-line_directive_in_verify @ L8` (registered from frozen/v2d's run of the probe; frozen/sys gave exit 3 internal_inconsistency, sys2 gives L8) and `sysroute_linemarker_route.c`: `rejected cerastes-program_file_read_as_system @ L12` (the route include after the pair; v2d gives line_directive_in_verify L8, sys gave internal_inconsistency). Both pass on sys2 unchanged (pre-registered, no 160 correction). The resumption marker names the file as run_tests.py passes it (`tests/scalar/negative/<name>.c`), with marker line numbers equal to the physical lines so logical and physical lines agree. Twin: `tests/scalar/sysroute_free_quoted.c`.

## Mutants (design section 4): see report 1's table; additionally the two linemarker tests kill "primary->next is an internal error" and "the continuation's children are not walked as the primary's".
Not run: macOS; the mutation harness; the symlink and `/usr/local/include` routes (no test, as in report 1).
