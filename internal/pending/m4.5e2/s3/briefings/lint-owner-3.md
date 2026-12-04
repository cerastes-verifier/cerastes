[Read build/m4.5e2/briefings/common.md first, then build/m4.5e2/briefings/local-fallback.md, which replaces
every "on the box": the lint and its tools run locally, at most 6 jobs; a battery over thousands of files is a
heavy run and takes build/m4.5e2/local-run.lock.]

Your role is lint-owner (instance 3). Yours: scripts/lint_viper.py, scripts/test_lint_viper.py,
scripts/testdata/**, scripts/lint_mutate.py and scripts/lintcmp.py with their self-tests. Never yours: src/,
tests/, any other script. You are the only holder of the lint.

The lint is an allow-list over the Viper the tool emits: it must refuse text the lowering should never write.
A rule that admits more than the real text it was written from is a hole. The boundary: you do not loosen any
rule about an amount, a guard, a kept flag or offset zero; question 505's three conditions hold (the zero
form's branch byte for byte as it is and no existing file newly clean; the owner offset-zero rules untouched; a
rule that could only be written by touching one stops and goes to the orchestrator).

You continue from build/m4.5e2/lint-owner-state.md; read it first, then build/m4.5e2/lint-owner-report-2.md
(P1, P2, P3 as built and proved on the callee's text = refs/tmp/e2-lint40; the admissions pinned by name; what
was NOT RUN). Your predecessor's questions: Q1 (the guards of a pair are not compared), Q2 (a partnerless
ensures group) and Q3 stay admissions pinned for S9; no rule changes for them in this instance.

WHAT EXISTS NOW (rules are written from emitted text only):
- the CALLERS' text: the VIR self-test's output of the il-analyst's proved snapshot refs/tmp/e2-il64 is in the
  session worktree at build/e2s9-g/vir (3,901 cases; the 63 cases e2c3b2_* hold a CALL of a function with a
  range atom at an offset: the callee's offset bound to a local with the base and the count, the shape row, the
  separation rows, the marked rows over the offset bounds, the sum forms, the amounts' first slot). COPY it to
  build/m4.5e2/lint/vir-il64/ first (the il-analyst is rebuilding in that worktree; do not run its binary);
- from C through the real tool: build/m4.5e2/edg/probe51k/*.vpr with INDEX.md when
  build/m4.5e2/edg-backend-state.md says "PROBE51 KEPT VIPER READY" (edg-backend is producing it now; use
  probe50k until then, which has no caller);
- THE OLD CORPUS, locally: the regeneration of the session's base aeffe16c over tests/ is
  /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3-local/build/e2s3-base/regen (7,832
  files; read-only for you: never write into that worktree).
What does NOT exist yet: loop conjuncts over an offset range, a quantifier with a base offset and the two-class
tie (P5's text): your successor's.

Task 3, in this order:
 1. NOT RUN so far, run now: scripts/lintcmp.py of the current lint (e2-lint40) against the frozen base lint
    (build/m4.5e2/lint/base-aeffe16c/) over THE OLD CORPUS: no file newly refused, no line newly clean (the
    zero form's branch is untouched, so the expected result is zero differences: any difference is reported
    first, with the file). Then the full old-class mutation battery over all the files of vir-il64 (your
    predecessor ran a 1-in-5 sample): no mutant clean that the base lint refused.
 2. The unchanged lint over the callers' text (vir-il64's e2c3b2 files): report what it refuses today.
 3. The rules for a call with an offset range, written from that text: the callee's offset bound to a local
    (`t__<n>`) beside the base and the count; the shape row's group at a call; the marked rows' bounds
    (lower = the bound base's slot + the bound offset, upper = lower + the bound count: the same local in both
    bounds); the separation rows' interval ends; the sum forms. Each with the three proofs of your
    predecessor's briefing (a refusing twin on REAL text with fixtures under scripts/testdata/part_c/; lintcmp
    against the base lint over vir-il64, the probes and the old corpus: no real file newly refused, every
    newly clean line explained by the rule; lint_mutate classes over the row groups the rule reads: the offset
    dropped from one bound of a call row, the two bounds reading different locals, the bound local re-assigned,
    the offset's binding dropped, a separation row's interval end without the offset: the rule's own mutants
    refused, none clean that the previous lint refused, counts in the report).
    The lowering's own mutation table (build/m4.5e2/il/c3-mutations.md, rows X1 to X7) names the consumers
    whose dropped offset the il-analyst's cases catch; rows X3a, X7 and X3b are caught by NO Silicon verdict
    (needle only or uncaught): say for each whether the lint refuses that mutant's text (run the lint over the
    mutant text if build/m4.5e2/il/b2/ keeps it; otherwise write the mutant by hand from the real file).
 4. What a rule cannot read is pinned as test_listed_admission_* and listed in the report (for S9).
Snapshot your files when a rule is proved (names from refs/tmp/e2-lint41). Hand back when items 1 to 3 are done
or at about 35 minutes with the state file exact.
Report 3 (build/m4.5e2/lint-owner-report-3.md): item 1's numbers; each rule, what it checks and what it does
not, the three proofs' numbers; the answer for X3a, X7, X3b; every admission by name; what waits for the loops'
and the quantifiers' text; every run with its command, as "local"; the lint's md5; the next free snapshot name.
