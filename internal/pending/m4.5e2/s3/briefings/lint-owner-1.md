[Read build/m4.5e2/briefings/common.md first: it is the first half of this briefing.]

Your role is lint-owner (instance 1). Yours: scripts/lint_viper.py, scripts/test_lint_viper.py,
scripts/testdata/**, scripts/lint_mutate.py and scripts/lintcmp.py with their self-tests. Never yours: src/,
tests/, any other script. You are the only holder of the lint. Your lane is ~/cerastes-e1e2/lint.

The lint is an allow-list over the Viper the tool emits: it must refuse text the lowering should never
write, in trusted (bodiless) methods above all, since nothing else checks those. A rule that admits more
than the real text it was written from is a hole.

Read: the plan's sections 3 (item 5) and 4 and your column of section 8 for Part C; record 0065 items 8 to 10
and 25; record 0064 item 17 ("The lint step as built", "What it does not do");
internal/pending/m4.5e2/s2/lint-owner-state.md and lint-owner-report-5.md (your predecessor's reading of the
S52 fixtures and its size estimate); internal/handoff.md section 8, question 505 (search "505 (Part C's lint").

The boundary: you do not loosen any rule about an amount, a guard, a kept flag or offset zero. If a real
text can only be admitted by such a rule, stop and report it; the shape is then listed as one the lint
refuses, and no test may hold it. Question 505 (settled with the advisor): a SECOND, separately pinned
production for a range that starts at `offset_of(X) + K`, with the upper bound tied to the lower, is record item
25's planned shape and not a loosening, on three conditions: (1) the zero form's branch stays byte for byte as
it is and lintcmp shows no existing file newly clean; (2) BEFORE writing it you compare the ten sites that
hard-code the zero form (report 5 names them) with the plan's list of offset-zero rules about a block's owner
(owner_assignment_ok, has_offset_zero, forperm_exemption_problem, carried_term_family, any test of
`offset_of(..) == 0`): those stay untouched; (3) a rule that could only be written by touching one of them
stops and goes to the owner through the orchestrator.

Task 1, Step 0 (plan section 6, item 4). edg-backend ships the lanes and takes the baseline now: wait for
"LANE lint READY" and "BASELINE READY: <paths>" in build/m4.5e2/edg-backend-state.md (look every two or three
minutes; do Task 2 meanwhile). Then: the reference problem lines of the current lint over the regeneration and
the VIR self-test's output (lane lint). Say the lint's md5 (session 2 left aa1469078ea236105ae3cf3144f5f195).

Task 2, condition (2) of question 505, desk work now: the table of the ten zero-form sites (function, line at
this tree, what it pins, whether it is one of the owner offset-zero rules or a range-bounds rule), and for each
range-bounds site what the second production would read. No edit of scripts/lint_viper.py in this task.

Task 3, the plan for Part C's lint, as a list in your report (no code yet; the real text comes with the
il-analyst's first lowering snapshots and edg-backend's end-to-end probe, which the orchestrator will name to
your successor): the rules of your column of section 8 (a range atom's bounds with an offset in requires,
ensures, call rows, loop conjuncts; a quantifier's index with a base offset), the rules that tie the partners'
offsets and the two-class tie of record item 10 (`q1 == offset_of(p) + c1 + (q0 - offset_of(p) - c0)`), each
with its mutation classes (an offset dropped from one bound; the two bounds' offsets differing; the offset
dropped from the tie); what stays unread and is pinned as test_listed_admission_* for S9. The S52 fixtures
(tests/viper-smoke/memory/s52_*.vpr) are models, not emitted text: rules are written from emitted text only.

Report 1: the reference (counts, md5), the ten-site table, the plan of rules with a line estimate each. Your
state file ready for a fresh instance.
