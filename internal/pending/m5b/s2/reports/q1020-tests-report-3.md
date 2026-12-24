# q1020-tests report 3 (the run on the repair; 2026-12-23T20:27Z)

## Outcome
[R] Everything I ran on the repaired build passes. All of it ran before the 20:23Z merge of M4.7 into the worktree.
- My 52 test files (`run_tests.py -j 2`): 256 passed, 0 failed.
- `TwoReadingsTokenBoundaryTests` and `TwoReadingsHeaderTests`: 6 of 6. Every pair comes out as two tokens: 0 wrong of 8,100 (C)
  and 9,216 (C++), both readings (119 and 168 were wrong before the repair).
- `TwoReadingsDriverTests`: not re-run by me; q1020-impl-2's state file says the 11 `TwoReadings*` tests pass.
- `--check-headers` 11403 of 11403; `check_doc_examples.py` 0 problems.

## Changes since report 2
- Placed `negative/two_readings_define_static_assert.c` and `_c11.c` (`annotation_macro_changed` @ L6, both modes).
- The Python splitter follows the driver: `\u{..}` is a universal character name, a stray backslash "cannot be split";
  `\u{e9}` added to the spellings.

## Whole harness self-test
Discarded as asked. It was already ended when I looked (exit 143 at 20:26:12Z; I did not send the signal); nothing of it or of
mine is running. Its log is dots only, with no names or times, so I cannot say which classes had finished by 20:22Z. It shows
three `F` marks among the first 250 or so tests; I cannot tell which tests or which tree, so check.sh's self-test is the check.
