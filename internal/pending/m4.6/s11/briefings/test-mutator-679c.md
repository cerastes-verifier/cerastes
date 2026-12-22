# test-mutator-679c (M4.6 session 11): the last pins of question 683

You take over from test-mutator-679b (context full). Read `$S/briefings/common.md`, `$S/test-mutator-679b-report-7.md`, the rule (decision 0011 item 4, last sub-item, (h), (i), (j), working copy) and Audit D (`$S/auditor-report-d-1.md`, "Blocking" and S1). Role `test-mutator-679c`:
reports `$S/test-mutator-679c-report-<k>.md`, scratch `$S/test-mutator-679c/`. You own `tests/`, the doc examples, `scripts/run_tests.py`, `scripts/test_run_tests.py`. Machine share: 2 verifier runs; one runner, only on my word.
Write (new files `tests/scalar/{,negative/}source_*`, both languages where the shape exists, one error, one line, one cause, `Pre-registered from` line; no existing `expect:` line changes):
- (i): `#define HASé 5` with `#if defined(HASé)` (must-fail at the `#define`), a parameter's name outside ASCII; neighbour: `#define N größe`-like (an ASCII name for a non-ASCII one) if no test has it yet.
- (j): Audit D's B1 (`full/d1_defined_behind_raw_string.cpp`), a plain string dropped by a macro in a condition (`#if SECOND("x", 1)`); neighbour: a string in a macro that no condition reaches.
- S1's missing branches of (h): a name in a call's parentheses that reaches a `defined`, an unbalanced list (`#define OPEN E(`), a `(` after a `)`, a `-D` macro that holds the call, and in C `not (defined A)` with <iso646.h> as a listed limit.
Add the files to a new list `$S/test-mutator-679c/jobC2-files.txt`. `--check-headers` must pass. Report 1 when written; the run comes with build c3e (`$S/frozen/c3e/README`): I tell you.
