# test-mutator-667b (M4.6 session 10): takes over question 667's tests from test-mutator-667

Read first: `$S/briefings/common.md` (S = `$W/build/m4.6/s10`), `$S/briefings/test-mutator-667.md` (the first instance's
briefing), its state file `$S/test-mutator-667-state.md` and its reports `$S/test-mutator-667-report-{1..5}.md`, then
the record (decision 0011 item 4, sub-item "No configuration macro read in a verified file", in
`internal/decisions/0011-verify-driver.md`: it changed today; read all of it) and Audit A's report
`$S/auditor-report-a-1.md`. Role `test-mutator-667b`: report `$S/test-mutator-667b-report-<k>.md`, state
`$S/test-mutator-667b-state.md`, scratch `$S/test-mutator-667b/`. **Machine share: 3 verifier runs. One `run_tests.py`
runner, and only when I say so.** Your files: the new tests of this item (the `config_*` files under `tests/`, the
re-expected pair `tests/memory/{,negative/}lit_has_paste_not_a_file_query*.c`, the re-pointed `twin:` lines), the two
doc examples, `tests/README.md`, the harness (`scripts/run_tests.py`, `scripts/test_run_tests.py`).

**What changed since the first instance's last report.** c4 is withdrawn. The next build, c5 (being built by a fresh
edg-backend), has: `linux` and `unix` as formed-name targets again; rule (iii), every command-line macro's body is a
root of the formed-name pool (Audit A's B1); a sixth group H of 107 public names (`$S/orch-scan/b3-names-line.txt`;
`<float.h>`'s C23 `FLT_SNAN`, `DBL_SNAN`, the `DEC32_*` family, the C23 `<tgmath.h>` macros `acospi` ... `ufromfpx`,
C++ `isascii`, `timeradd` ...; 213 names in all); and **a paste precondition on the formed-name route**: a name is
formable only when some replacement list feeding the pool holds `##`/`%:%:` (any `#define` of a verified file, every
command-line macro, every macro the pool reaches). With a paste reachable, the pool still counts any concatenation of
the program's identifiers (a listed limit, fail closed).

**Job 1 (first, report 1, no run): predict the formed-name flips of c5.**
1. From the union tables `$S/667/evidence/allh/union.raw` and `union.x.raw` (`#define` lines of 260 glibc and 108
   libc++ headers), compute the system macros whose replacement list, directly or through the macros it names, holds a
   paste (check glibc's `INT64_MAX` -> `__INT64_C`, `UINT64_C`, `INT64_C`).
2. List the existing tests (and doc examples) that write `##` in a `#define`, or name one of those macros, or include
   a header... (no: naming is what makes a macro reachable) -- i.e. the files where c5's paste gate opens.
3. For each such file, an unbounded-piece formability check for all 213 names: can the name be written as a
   concatenation of two or more identifier tokens (and number pieces) of the file's own text plus the replacement
   lists of the macros it reaches? (The first instance's `paste_scan.py` tried two or three pieces; `unix` took four.)
4. Each hit is a predicted flip: report it at once (a message in your report; hand back) with the name and pieces.

**Job 2 (report 2, no run):**
- `tests/scalar/config_paste_one_letter_names.c` (CAT plus `u`, `n`, `i`, `x`) is now refused by c5 (the listed
  limit): re-register it, before its first run on c5, as a must-fail pin of the limit: move it to
  `tests/scalar/negative/`, `rejected cerastes-config_macro_read @ L<the earliest own piece's line>` (the route reports
  at the earliest place in a verified file that supplies a piece; write your reading and say so in the header), its
  `Pins:` line naming the limit. Its twin: the must-verify below.
- A new must-verify: identifiers `u`, `n`, `i`, `x`, `f`, `add` (and `l`), no paste reachable (only `<cerastes.h>`,
  no `##` anywhere), `native-ok`, both modes: verified (the paste gate is closed).
- Group H pins: `#include <float.h>` then `#ifdef DBL_SNAN` (C, direct read, `platform: linux` if the header matters),
  and in C++ `isascii` named in code after `<cctype>` (direct read). Expected `@ L<line>`.
- Leave the five pins of report 5 as they are, except item 5 (`config_read_paste_defined_operator_linux.c`): it stays
  (linux is a formed-name target again).
Then wait for `$S/frozen/c5/README` and my word; the run on c5 is one runner over every new and changed file.
