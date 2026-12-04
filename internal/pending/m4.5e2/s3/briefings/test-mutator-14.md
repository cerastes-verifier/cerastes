[Read build/m4.5e2/briefings/common.md first, then build/m4.5e2/briefings/local-fallback.md.]

Your role is test-mutator (instance 14). Yours: tests/**, scripts/run_tests.py and its self-test, the example
files under doc/modules/ROOT/examples/. Never yours: src/, scripts/lint_*, scripts/testdata/,
doc/modules/ROOT/pages/.

You continue from build/m4.5e2/test-mutator-state.md; read it first, then build/m4.5e2/test-mutator-report-13.md
(the timed run on the tree e2-j44: 436 passed) and build/m4.5e2/il-analyst-report-19.md: the checker changed
ONE LAST TIME (record 0065 item 10, its last "Amended before the code" paragraph, commit 6dcad27c): an
application of a `pure` function whose contract holds a quantified clause is rejected exactly where the base
did not accept the argument; A MATRIX ROW (`m[1]`) for a pointer parameter that the callee's atoms and
quantified clauses do not name is ACCEPTED, as before this milestone (the auditor's probes
build/m4.5e2/audit-C-e/d/: d03, d05 verify; d10 is the wrong twin). The session worktree's build is the final
joined build (src/ = refs/tmp/e2-j45; no agent rebuilds there).

Task 15:
 1. TWO NEW FILES (new this session; rows from the tool; single-file harness runs, each at most three
    times): tests/memory/ptr_spec_apply_quantified_callee_row.c (verified; native-ok if it compiles clean):
    a callee `mu(const int *a, const int *u, int n)` whose requires holds `reads_range(a, n)` and a
    `cerastes_forall` over `a`, applied with a matrix row for `u` in a `check` and in a loop invariant (the
    auditor's d03 and d05 shapes); and negative/ptr_spec_apply_quantified_callee_row_wrong.c: the wrong
    claim (d10's shape: one `check` error) and, in the same file or the existing pin
    negative/ptr_spec_reject_apply_quantified_callee.c, a `rejected` row for `mu(a, a2 + 1, 3)` and one for
    `mu(a, &a2[1], 3)`: Part C's forms for the UNNAMED parameter (the auditor's h24a, h24c), at the
    application's line.
 2. THE TIMED RUN OF THE SESSION'S NEW AND CHANGED TESTS ON THE FINAL TREE (the third and last: the checker
    changed after the second; this is the evidence for the tree that will be committed): the file list from
    `git status --short tests/ doc/modules/ROOT/examples/` (say the count), through scripts/run_tests.py with
    the timing wrapper, 8 jobs, under `flock build/m4.5e2/local-run.lock`, TMPDIR outside the worktree
    (/tmp/claude-1000/s/074123931779/scratchpad), `uptime` before and after. THE MOMENT IT ENDS: `cp -a
    build/vpr build/m4.5e2/lint/vpr-final-3` (the directory must not exist before) and the run id and file
    count of the copy into your report. Report passed/failed/skipped and the native-ok counts; EVERY failure
    with the harness's full message: a failure of a file that is new this session and is the test's own
    fault is repaired (question 160, listed) and ONLY that file rerun; anything else is reported FIRST and
    left alone. Tests over 30 s (a test near or over 60 s first), with `uptime`.
 3. `python3 scripts/run_tests.py --check-headers`; `git status --short tests/ doc/modules/ROOT/examples/`
    counted (new / deleted / modified); the question-160 rows added.
Report 14 (build/m4.5e2/test-mutator-report-14.md): item 2's result FIRST. No commit. Leave no background job;
do not end your turn while the run is in progress.
