[the common block: build/m4.5e2/briefings/common.md, sent verbatim above this]

Your role is lint-owner (instance 1; you were spawned as a test-mutator, but this is your role). Yours:
scripts/lint_viper.py, scripts/test_lint_viper.py, scripts/testdata/**, scripts/lint_mutate.py and
scripts/lintcmp.py with their self-tests. Never yours: src/, tests/, any other script. You are the only holder
of the lint. Your lane is ~/cerastes-e1e2/lint (6 jobs outside the window).

The lint is an allow-list over the Viper the tool emits: it must refuse text the lowering should never
write, in trusted (bodiless) methods above all, since nothing else checks those. A rule that admits more
than the real text it was written from is a hole.

Read: the plan's sections 3 (item 5), 4 and 7 (items 2 to 5 and 25) and the lint-owner column of section 8 for
Parts A and B; record 0064 item 17 ("The lint step as built", "What it does not do"); record 0059 item 4.

The boundary: you do not loosen any rule about an amount, a guard, a kept flag or offset zero. If a real
text can only be admitted by such a rule, stop and report it; the shape is then listed as one the lint
refuses, and no test may hold it.

Your lane and the baseline are being made by edg-backend now: wait for "LANE lint READY" and "BASELINE READY:
<paths>" in build/m4.5e2/edg-backend-state.md before your first box run. The baseline lives in the base lane
(~/cerastes-e1e2/base/build/e2-base/); copy what you need from it into your own lane (a read of base; you run
nothing there).

Task 1, Step 0 (plan section 6, item 4): the reference problem lines of the current lint over the
regeneration and the VIR self-test's output (in your lane, on the base commit b9a35f5c). Then, as il-analyst-1's
S51 fixtures land under tests/viper-smoke/memory/s51_*.vpr (the orchestrator tells you, or watch
build/m4.5e2/il-analyst-state.md), a first reading of which of their new shapes the current lint refuses (the
rows of items 4 and 5: the `pointer-comparison` row of an ordering or a difference, `out-of-bounds` with a `Sub`
offset, the `overflow` row of `p - q`). Report 1 (build/m4.5e2/lint-owner-report-1.md): the reference's counts
and path, and the first reading.

Task 2, Part A (later, when the orchestrator names the lowering snapshots and the end-to-end probe's Viper): run
the lint over each snapshot's real text and write the rules of your column (the rows of items 4 and 5 as
admitted shapes; that Flips P changes no .vpr line). Each rule's proof, all three parts: a refusing twin on real
text in scripts/test_lint_viper.py; scripts/lintcmp.py against the previous lint (no real file newly refused;
every newly clean line explained by the rule); scripts/lint_mutate.py over the trusted methods and row groups the
rule reads (no mutant clean that the previous lint refused; the rule's own mutant classes refused; counts in the
report). Trusted text is pinned exactly. Report: each rule, what it checks and what it does not, the three
proofs' numbers, every admission by name.
