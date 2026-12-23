# test-mutator report 1 (M4.7 session 4, step 1: Merge M's harness side)

## Outcome
**The merge's harness files are right** [R]: nothing to change.

- `tests/README.md`: the one conflict (area table) resolved with `main`'s `scalar/` row and ours for `memory/`; neither side had changed the
  other's row (compared with the merge base), and the result equals a three-way `git merge-file` of the file. Committed by the orchestrator in b0b4fb58.
- `scripts/run_tests.py`, `scripts/test_run_tests.py`: git's merge equals a clean three-way merge of each; no duplicated class, method or function.
  The two sides' changes do not meet: `main` adds `rejected <tag> @ none`, ours the `function-type:<row>` form and category.
- `run_tests.py --check-headers`: 11816 of 11816 ok, 0 orphan goldens.
- `test_run_tests.py`: **Ran 1475 tests, OK (skipped=2), rc=0** (`test-mutator/test_run_tests-v.log`).
- One thing to know: my first run of it was cut by my own 560 s `timeout` (rc=124) after showing one `F`. It did not recur in the full run. Its
  name was never printed; by its position it was about `HermeticEnvironmentTests.test_the_authority_tests_pass_in_a_poisoned_shell` [I], a test
  that runs a sub-suite, under a load of about 20. Part C's edits were going into the tree during both runs.
- The refusals `main` adds (`config_macro_read`, `ambiguous_source_text`) against our tests: not my measurement (your regeneration).
