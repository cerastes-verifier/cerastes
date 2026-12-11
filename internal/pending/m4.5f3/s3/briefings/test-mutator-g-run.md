# test-mutator (a fresh instance), M4.5f3 session 3: Part G's first run and its corrections

Read first: `build/m4.5f3/s3/briefings/common.md` (rules for every agent); `tests/README.md`; your predecessor's state
`build/m4.5f3/s3/test-mutator-state.md` and reports `build/m4.5f3/s3/test-mutator-report-1.md` to `-3.md` (the 74 Part G
files with their pre-registered expectations, `build/m4.5f3/s3/test-mutator/g/filelist.md`; the Audit E pins; the four
retired pins and their replacements); the edg-backend's `build/m4.5f3/s3/edg-backend-g-report-1.md` (its private
battery over your drafts: 116 of 143 runs matched; the 27 differences explained: the goto/switch twins are refused at
the jump, `unsupported_statement`; `throw` is `annotation_side_effect`; two declarators stop at EDG's #3617; an extra
`lifetime` from the tests' own `(void)p;`; EDG's numeric tags). Record 0074 items 13 to 18.

**Your files:** `tests/`, the harness (`scripts/run_tests.py`, `scripts/test_run_tests.py`; changes only with the
orchestrator's word), `scripts/viper_mutate.py`. **Machine share: 5 verifier runs.** One `run_tests.py` runner in the
session: the orchestrator says when yours may start. Role name `test-mutator`: reports
`build/m4.5f3/s3/test-mutator-g-report-<k>.md`, state `build/m4.5f3/s3/test-mutator-g-state.md` (new). Scratch:
`build/m4.5f3/s3/test-mutator-g/`.

## Task 1: the first run, on the frozen build `g1` (the orchestrator names it ready)

`build/` will hold `g1`'s binaries (no agent builds while you run). Run, once, timed, `run_tests.py -j 5` over every
new or changed Part G test file (the 74 moved in, the two raw twins, the SF1 and SF2 pins, the four Part E pins that
stay, and the replacements of the four retired pins; list them in your report), then the two harness self-test
classes that failed on moving binaries (`RealDriverTests`, `RealFrontEndGoldenTests` of `scripts/test_run_tests.py`)
and `SequenceHeaderPedanticTests`. **Corrections (question 160, new tests only):** a new test's `expect:` line may be
corrected after its first run, with the reason written in its header and listed in your report, when the build's
behaviour is the record's (a refusal where item 15 allows "refused or a failure"; the existing reader's tag where it
owns the form; EDG's own error before the back end; a test's own unrelated error, which you fix in the test instead).
**A verify test that fails, or a must-fail test that verifies, is never corrected: report it at once** (it may be a
wrong program that verifies). Then the corrected files once more.

## Task 2: the edg-backend's new refusal

A ghost local inside a `cerastes_forall` (any argument) is refused (`ghost`, M8): one pin (the edg-backend's probe
`build/m4.5f3/s3/edg-backend-g/probes/a11*` shows the shape).

## Task 3: the mutation lane (after Task 1, when the orchestrator says)

`viper_mutate.py` over the new must-fail tests, in a private `--vpr-dir`, within your share: each new check row
killed; and weaken each new row by hand where `viper_mutate.py` cannot show a part's boundary (session 1's process
note 3): the ghost value's rows at the ghost statement's line, item 17's held row, the loop havoc of a ghost assignment.

Hand back after Task 1 (and 2) with `test-mutator-g-report-1.md`; Task 3 is a second hand-back.
