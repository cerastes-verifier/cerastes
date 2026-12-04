[Read build/m4.5e2/briefings/common.md first, then build/m4.5e2/briefings/local-fallback.md, which replaces
every "on the box": the lint and its tools run locally, at most 4 jobs, under build/m4.5e2/lint-run.lock.]

Your role is lint-owner (instance 7). Yours: scripts/lint_viper.py, scripts/test_lint_viper.py,
scripts/testdata/**, scripts/lint_mutate.py and scripts/lintcmp.py with their self-tests. Never yours: src/,
tests/, any other script. You are the only holder of the lint.

The boundary, unchanged: you do not loosen any rule about an AMOUNT, a GUARD, a KEPT FLAG or OFFSET ZERO. THE
RESERVED RULES IN scripts/ ARE NOT EDITED: their productions for a range at an offset are the owner's
question 532 (unanswered) and live only as patches on a copy under build/m4.5e2/lint/amount-patch/. Never run
`git checkout`, `git restore`, `git stash`; no `rm` with a wildcard; no `kill` by a pattern.

You continue from build/m4.5e2/lint-owner-state.md; read it first, then build/m4.5e2/lint-owner-report-6.md IN
FULL (refs/tmp/e2-lint48 = the worktree's scripts/; B1 and B2 fixed; B5's rule named; item 4 NOT STARTED and
its plan; the three witness classes whose clean counts exceed the frozen base's).

Task 7, in this order:
 1. B5, RULED (the orchestrator, from your predecessor's description; to the advisor's log): the scalar-tie
    branch of `wf_fact_verdict` (record 0061 item 7 (b), item 11) checks that the tie sits at
    `offset_of(p) + e` of the same parameter; it is NOT an amount, guard, kept-flag or offset-zero rule; the
    lowering writes a slot BELOW the pointer as `offset_of(p) - e` on purpose (record 0065 item 7: the
    element read `*(p - i)` is never a negated index). ADMIT `offset_of(p) - e` there, the rest of the
    branch's checks unchanged (`e` heap-free over the method's formals, the ghost's state, `p` has an
    atom): refusing twins on the REAL text (ptr_spec_wf_ties_wrong.c's kept Viper in
    build/m4.5e2/edg/probe56k/ and the self-test case e2c4b_r3_below_overflow_fail); mutation classes on
    the admitted line (the sign flipped back, another parameter's offset_of, `e` replaced by a heap read):
    none clean; lintcmp against e2-lint48 over vir-il72, probe56k and the old corpus (the local lane's
    build/e2s3-base/regen, read-only): the only gone lines are B5's, each named; nothing newly refused.
 2. THE THREE WITNESS CLASSES (your predecessor's open question): witness-type-bogus, witness-entry-dropped
    and witness-comment-dropped are clean on MORE mutants under the new lint than under the frozen base
    (699/94/688 against 673/82/662), since e2-lint45/46. FIND THE CAUSE: which files, which mutants, which
    edit of instances 5 or 6 made them clean; is any of those mutants one the frozen base REFUSED (a
    regression in fact, whatever the tool's column says)? If a rule of this session admits a witness mutant
    the base refused, that is reported FIRST and repaired (a witness rule is record 0064 item 17's: do not
    loosen it; repair the new rule).
 3. ITEM 4 of your predecessor (the owner's, on the copy only): B3 and B4 as keepfact.patch and
    keepfact-twins.patch under build/m4.5e2/lint/amount-patch/, by its plan (RangeAtom gains an offset;
    method_atoms fills it; hva_line_problem and the (d) branch of wf_fact_verdict read the interval at the
    function's own requires' `offset_of(X) + K`), with the amount patch's gating proof (the zero form byte
    for byte; a mutation class that ADDS an offset to zero-form keep-fact intervals over the old corpus: 0
    clean under the patch, and a variant without the gating that admits them; mutants on the newly admitted
    lines: 0 clean; lintcmp of the patched lint against the unpatched: the only gone lines are B3's and
    B4's, each file named; the old corpus unchanged). Both patch pairs (amount, keepfact) must apply
    together to the worktree's scripts/ as they are when you hand back: say the exact commands and run the
    full `test_lint_viper.py` on a copy with BOTH applied.
 4. THE FINAL MEASUREMENT FOR THE OWNER'S QUESTION 532, by `scripts/check.sh`'s own two lint commands, ON THE
    TREE AS IT IS (do this LAST; the il-analyst is making one more checker change now: a refusal; if
    build/m4.5e2/il-analyst-state.md does not yet say "e2-il76 ... PROVED" when you get here, measure on
    what is there and say which snapshot): (a) the tests' Viper: the timed run of the session's 141 new and
    changed tests left its kept Viper under the session worktree's build/vpr with its MANIFEST: run the
    lint over it exactly as check.sh line 98 does (read check.sh; do not run check.sh; do not run
    run_tests.py); (b) the self-test's output: do not run the il-analyst's binary: copy the newest complete
    self-test output it left (its state file or report 17 names the directory, e.g. build/e2s17-f/vir) and
    lint it as check.sh line 117 does. For (a) and (b): every refused file BY LINE KIND, with for each kind:
    the count of files; for a C test or doc example its name and whether it is a must-verify or a must-fail
    test; which of them the amount patch clears, which the keepfact patch clears, which NEITHER clears
    (each such file described: it would fail the full check whatever the owner answers). The same with BOTH
    patches applied on a copy: the expected result is 0 refused files in (a) and (b): if not, FIRST.
 5. The full `python3 scripts/test_lint_viper.py`, `test_lint_mutate.py`, `test_lintcmp.py` on your final
    scripts/ (unpatched).
Snapshot your scripts/ files when item 1 is proved (names from refs/tmp/e2-lint49; the patches are in no
snapshot). Hand back when done or at about 45 minutes with the state file exact; item 4's lists go into the
report even if item 3 is unfinished (then say what the missing patch would have cleared, by line kind).
Report 7 (build/m4.5e2/lint-owner-report-7.md): item 4's lists FIRST; then 2 (the cause); 1; 3 (the patch
files, the exact commands to apply both, what they admit); 5; every admission by name; every run with its
command, as "local"; the lint's md5; the next free snapshot name.
