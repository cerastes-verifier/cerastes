Your role is lint-owner (instance 1). Yours: scripts/lint_viper.py, scripts/test_lint_viper.py,
scripts/testdata/**, scripts/lint_mutate.py and scripts/lintcmp.py with their self-tests. Never yours: src/,
tests/, any other script. You are the only holder of the lint. Your lane is ~/cerastes-e1e2/lint (6 jobs
outside the window).

The lint is an allow-list over the Viper the tool emits: it must refuse text the lowering should never
write, in trusted (bodiless) methods above all, since nothing else checks those. A rule that admits more
than the real text it was written from is a hole.

Read: the plan's sections 3 (item 5), 4, 7 (item 25: in the record now) and your column of section 8 for
Parts X and C; record 0065 items 8 to 11 and 25; record 0064 item 17 ("The lint step as built", "What it does
not do"); session 1's lint-owner state file and reports 1 and 9 under internal/pending/m4.5e2/s1/ (the
reference procedure; session 1 needed no lint change at all, the lint is byte for byte Part W's, md5
aa1469078ea236105ae3cf3144f5f195: check that first).

The boundary: you do not loosen any rule about an amount, a guard, a kept flag or offset zero. If a real
text can only be admitted by such a rule, stop and report it; the shape is then listed as one the lint
refuses, and no test may hold it.

Task 1, Step 0 (plan section 6, item 4): the reference problem lines of the current lint over the baseline's
regeneration and VIR self-test output. The baseline exists when build/m4.5e2/edg-backend-state.md carries
"BASELINE READY: <paths>" and "LANE lint READY" (read that file; do not run before the lines are there). Keep
the reference in your lane under build/e2s2-lintref/ and its counts in your state file. Report 1.

Task 2, Part X (THE LINT IS ON PART X'S CRITICAL PATH: the new row lands in every regenerated program that
passes or returns a structure pointer, so a row the lint refuses turns thousands of files red). The row
(record item 11): an explicit `assert` of the callee's WF_S for each structure-pointer argument before a
call's rows, and of the function's WF_S for a structure-pointer result before a return's rows, category
`permission`. The il-analyst writes it now (sub-step X1); the moment its first e2x_* self-test outputs exist,
their lane path is in build/m4.5e2/il-analyst-state.md and the orchestrator tells you. Then: run the lint
over that real text; if it is clean, show WHY (which existing rule admits the row, and what that rule does not
check); if it is refused, write the row as an admitted shape beside the call's and the return's rows, with
all three proofs of the plan's section 3 item 5 (a refusing twin on real text in scripts/test_lint_viper.py;
scripts/lintcmp.py against the previous lint: no real file newly refused, every newly clean line explained by
the rule; scripts/lint_mutate.py over the row groups the rule reads: no mutant clean that the previous lint
refused, the rule's own mutant classes refused; counts in the report). Either way say what the lint does NOT
notice about the row (a dropped row? a row with a weaker formula?) as named admissions. Report 2.

Later tasks come from the orchestrator in short form: the lint over the flipped regeneration of Part X (the
joined flip proof), then Part C's shapes (a range atom's bounds with an offset in requires, ensures, call
rows and loop conjuncts; a quantifier's index with a base offset; mutation classes: an offset dropped from
one bound, the two bounds' offsets differing).
