# test-mutator (a fresh instance), M4.5f3 session 1: Part A's remaining tests, then Part A's run

Read first: `build/m4.5f3/s1/briefings/common.md` (rules for every agent); `build/m4.5f3/s1/briefings/test-mutator-1.md`
(your role, files, share: **5 verifier runs**); your predecessor's reports `build/m4.5f3/s1/test-mutator-report-1.md`
to `-report-5.md` and its state file `build/m4.5f3/s1/test-mutator-state.md` (take it over: the 74 Part A files in
`tests/annotations/{,negative/}seq_*.c`, the list `build/m4.5f3/s1/test-mutator/part-a-tests.md`, the harness case
`SequenceHeaderPedanticTests` in `scripts/test_run_tests.py`, the 17 S60 smoke files); **record 0074**
(`internal/decisions/0074-ghost-sequences-and-ghost-code.md`), items 1 to 7 closely (item 2 now has "The `typeof`
copies", item 4 "Where they surface"). **Rule from the orchestrator:** the generator under
`build/m4.5f3/s1/test-mutator/gen/` is never re-run; every change to a file it wrote is made by hand.

## Now

1. **The flag:** the edg-backend has landed the sequence header in `include/cerastes.h`. Flip
   `SEQUENCE_SURFACE_LANDED` to `True` in `scripts/test_run_tests.py`, then run `python3 scripts/test_run_tests.py
   SequenceHeaderPedanticTests` (no verifier) and report it.
2. **New tests the record added** (write now, run later with the rest): (a) item 2's `typeof` excusal: must-verify
   files where a `pure` function, a getter-free `pure` application and nested forms stand as the operand of `_take`,
   `_drop`, `_concat` (each side) and `_at` in a `requires`, an `ensures`, a `check`, an invariant and a `pure` body
   (getters are Part B: not yet); and the must-reject twins the record names: an application inside a `__typeof__`
   written in code (`spec_call_in_code`), inside a type in code, and inside a hand-written `__typeof__` cast in an
   annotation whose expression is not at the call's operand position; (b) the protected names: a user `#define` of
   `cerastes_seq`, of an operation macro (`cerastes_seq_len`), of `cerastes_seq_tag_` (a struct of that name), of
   `CERASTES_GHOST`, `CERASTES_LEMMA` (each a must-reject, the tag the existing protected-name tests use: look at
   them); (c) item 4's must-verify tests that rely on each implied fact (your predecessor's
   `seq_element_range_param.c`, `seq_result_range_used.c` cover two: check they rely on the fact). List each new file
   with its record item in your report.
3. Then wait: **Part A's run** is scheduled by the orchestrator on a frozen build of A2 and A3 (not yet built). When
   it comes: one `run_tests.py` over `tests/annotations/` sequence files (and the S60 smoke files), `--jobs 5`, timed;
   each result against its registered `expect:` line; question-160 corrections by hand with the reason in the
   header, each listed; a failure that is not a test's own mistake is a finding for the orchestrator, never an
   expectation change.

Report as `test-mutator-report-6.md` (now) and `-7.md` (the run).
