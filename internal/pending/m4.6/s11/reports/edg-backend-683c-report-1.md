# edg-backend-683c report 1 (M4.6 session 11): c3e, rules (i) and (j)

**Outcome.** Both rules are built and frozen as `frozen/c3e` (sources `c3e-src/`). Audit D's B1, B2 and "another cause" are refused. No
tracked test changed. No commit; no process of mine is running. All [R] unless marked.

## Built
- **(i)** `PpHazards::non_ascii_names` (pp_scan.cpp): a `#define` of a verified file whose macro name or parameter name holds a byte from
  0x80 (or a UCN of such a character) is refused at its line. Read from the file text, so a skipped group's `#define` is refused too.
- **(j)** `PpCondition::string_literal`: a string on an `#if`/`#elif` line, at that line. `pp_refused_condition_strings`: a list of the
  program (command line included) reached from the line, at the line; in a program macro that a system condition expands, at its
  `#define`; a system list only for `R`, `LR`, `uR`, `UR`, `u8R` before a quote (noted in C too).
- Both at the last gate, tag `ambiguous_source_text`, one cause a line. `internal/encoding.md` updated.
- Self-test cases for both (961 passed). The system raw-string case has a self-test only (no fixture header holds one), as you asked.

## For the record (yours)
1. (j)'s "a list that the line reaches" starts from the names that are EXPANDED, as (f) and (h): `#if !defined(LOG_PREFIX)` with a
   string macro `LOG_PREFIX` is accepted. A `defined X` after another name on the line (`A && defined(LOG_PREFIX)`) is refused:
   over-refusal, the same operand rule as (f).
2. (i) covers skipped groups (text, not the IL).

## Checks
- Build -Werror clean; `scripts/format.sh --check`: 141 conform.
- Audit D's 241 probes, c3d against c3e: 30 differ, **0 refusals lost**; B1, B2, their variants and both "another cause" lines are now
  refused (some files gain a second error at the non-ASCII `#define`). Audits A to C, 1469 files: 1 differs, 0 lost
  (`b/p1/b5/live_if.cpp`, a raw string opened on an `#if` line, was accepted: (j)). `edg-backend-683c/audit-d.txt`, `audit-abc.txt`.
- Sweep, 517 tracked files with a trigger: against `frozen/base` (456 files) 3 differ, only because the base binary's
  `vlibc_source_fixture` option reads another tree's vlibc; those 3 are the same against c2d. 679's 61 tests against c2d: none differs.
- System headers (683's and 683b's all-headers, feature and condition files): no refusal, output the same as c2d.
- Hook runs on every untracked, `source_*`, `pp_*`, `config_read_*` test and doc example: 1339 runs, each as its header says (6 name a
  header file in `expect:`, compared by hand). The 15 files of `test-mutator-679c/jobC2-files.txt` are among them.
- NOT run: check.sh, run_tests.py (so warnings and native-ok are unchecked), harness/vir/walk self-tests, lint, build_docs.sh.

## To know
`build/cmake`'s ninja log was truncated ("premature end of file") and ninja rebuilt 26 targets on each call for a while (a build of
mine piped into `head` may have added to it). `ninja -t recompact` and one complete build fixed it: the next call did no work.
