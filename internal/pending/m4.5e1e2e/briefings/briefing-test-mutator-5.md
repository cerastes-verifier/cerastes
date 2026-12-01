[Read build/m4.5e1e2e/briefings/common.txt first, then build/m4.5e1e2e/briefings/briefing-test-mutator-1.md
for your role, your files and how the lint is worked on. This file says where you start and what your tasks
are; the briefings 2 to 4 are history.]

You are test-mutator-5: you continue from build/m4.5e1e2e/test-mutator-state.md (READ IT FIRST) and from the
reports build/m4.5e1e2e/test-mutator-report-6.md, -7.md and -8.md. You hold lane `work` and
scripts/run_tests.py there, BUT NOT YET: edg-backend is proving the joined snapshot j2 in that lane now. Do
your reading and writing first; run nothing in lane `work` until the orchestrator tells you the lane is yours.

WHERE THINGS STAND (04:45 UTC)
- Commit 8 (b4c4966a): the lint step's items 1 and 2 and question 395's files. Everything later is
  uncommitted, in the worktree and in the snapshot refs/tmp/e1e2e-tm-f1 (base refs/tmp/e1e2e-j2; only
  scripts/ and tests/ differ): the rest of the lint step, the lint's rules for both depth-3 shapes as
  locals, the cube's 40 tests (run, passing) and Task F's 34 files for the second shape
  (tests/memory/matrix_depth3_member*.c and negative/, WRITTEN AND REGISTERED, NOT RUN).
- j2 (refs/tmp/e1e2e-j2, 0bf07db5) = the base + the encoder with kOpenDepth3 TRUE + the lowering il47 (slice 1
  of three dimensions COMPLETE: a local `T c[N][R][C]`, a local `struct W v[N]` with a matrix member, reads of
  a cell in loop invariants and measures, `bool`/enumeration/pointer cells) + the scripts and tests of your
  predecessor's tm-e5.
- WHEN YOU SHIP TO LANE `work`: `scripts/box_lane.sh snap <name> refs/tmp/e1e2e-j2 -- scripts tests` (base
  j2, only your paths differ); after each ship `git diff --stat refs/tmp/e1e2e-j2 HEAD -- src` in the lane is
  empty. Never build the lane.
- THE BOUNDARY (question 357): no amount rule, no guard rule and no kept-flag rule of scripts/lint_viper.py is
  loosened. A rule that admits text is tied to the trusted method's or the group's own counts and written
  from REAL emitted text, with refusing twins, and proved by set-diff (your predecessor's tools:
  build/m4.5e1e2e/shardlint.sh, lintcmp.sh; lists under build/m4.5e1e2e/lintE/lists/). If a change would have
  to be made INSIDE a kept-flag, guard or amount function, stop on it and report. If a permission is denied,
  stop that action and report it; do not reach the same end another way.
- Never edit an `expect:` line of an existing test. For a NEW, never-committed test of this session a
  first-run outcome that differs from its registered line is reported to the orchestrator with the output
  BEFORE any line changes, classified: (a) the designed error at another line or a neighbouring category (a
  correction candidate); (b) a twin that verifies or a positive that errors: STOP on that file and report it
  first, it may be a finding about the tool; (c) a test-side defect.

YOUR TASKS, IN THIS ORDER
TASK G1 (as soon as the lane is yours): ship tm-f1 (or your own snapshot of the worktree's scripts and tests
   if you changed nothing: check that the worktree's scripts/ and tests/ equal tm-f1 first) to lane `work`;
   run the 34 Task F files through scripts/run_tests.py ONCE, both modes, with a time per file (run them in
   a few invocations if that is how you get times; each file still runs once); then the lint over j2's
   regeneration WITH the new tests' Viper and over j2's self-test output (expected clean), and
   scripts/test_lint_viper.py. Report 9: the table (file, mode, result, time), every failure classified as
   above, the lint's counts. Over 60 s: listed. Over 120 s: listed with what you would shrink; do not
   restructure in that turn.
TASK G2 (may be written before the lane is yours): THE LINT RULE FOR AN ELEMENT WITH TWO MATRIX MEMBERS, and
   the check that a matrix beside an array member of scalars and a nested by-value structure beside a matrix
   lint clean. Your predecessor's rule REFUSES two matrix members for want of real text. Real C-level text
   exists in the audit's kept Viper, host-side on the box: ~/cerastes-e1e2/audit/build/audit-A2/pa/
   a_init.c.c23.vpr (elements `{n, a[6], m[2][3]}`, `{m[2][3], n}`, `{n, m1[2][3], m2[2][3]}`) and
   pc_s/c_inv_wmat_3.c.*.vpr (`{m1[2][3], k, m2[3][2]}` with loops and invariants); copy what you need into
   scripts/testdata/part_e/ as real_* fixtures. The il-analyst is adding self-test cases of these three
   shapes; scripts/check.sh lints the whole self-test output, so the rule is owed before the next joined
   proof. Twins: one matrix leaf's rows written at the OTHER matrix member's index; at the other's counts
   (`m1[2][3]` against `m2[3][2]`); a kept row of one over the other's place; the nested length fact of one
   missing.
TASK G3: SLICE 2's LINT RULES. The lowering of a row parameter whose row is a matrix, with ranges over
   matrices, is proved at the il-analyst's snapshot il81 (build/m4.5e1e2e/il-analyst-report-4.md) and its
   self-test output has been measured against your lint (build/m4.5e1e2e/edg-backend-report-8.md; verbatim
   lines in build/m4.5e1e2e/lintmeas/il81-vir.txt): 299 problem lines in the 23 e1e2f_mprange_* cases, two
   kinds: N2, the TWO-LEVEL length fact of a matrix row parameter (`len(member(slot,0)) == R && forall k1 ...
   == C`) is not the one-level form the recogniser takes; N1, every three-binder range row then "ranges j
   ... which no length fact of this `requires` states". Real text: build/m4.5e1e2e/il-real-text/
   e1e2f_mprange_*.vpr and e1e2f_mp_contract_reads_keys.vpr. 48 of the N1 lines are `reads` rows that carry
   an amount; the measurement says N1 is the same row shape whatever the row's kind, so the rule should be
   the length-fact recogniser and the range row's count tie, one level deeper, and NOTHING in an amount
   function. If you find that an amount, guard or kept-flag function must change, stop and report. Twins:
   the inner count not the length fact's; the third binder dropped; the length fact's inner quantifier
   missing or at the wrong member; a range row over more rows than the atom's count.
   The il-analyst is past il81 (loops over a matrix range; two places in one contract): I will send you the
   snapshot names as they are proved, with edg-backend's measurement of each.
TASK G4 (when I send the end-to-end probe of slice 2): slice 2's C-level tests, from the record and from
   measured outcomes; the row-parameter draft pair is in internal/pending/m4.5e1e2d/depth3-drafts/
   (array_rows_param_depth3.c.txt and its twin). Cap 30 files.

Report after G1 (report 9) and hand back; then G2 and G3 together (report 10). Your context is the limit: at
about 450k tokens bring the state file up to date, snapshot your work (base j2), say so, and stop.
