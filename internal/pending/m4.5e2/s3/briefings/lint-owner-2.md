[Read build/m4.5e2/briefings/common.md first, then build/m4.5e2/briefings/local-fallback.md, which replaces
every "on the box": the box is down; the lint and its tools run locally, at most 6 jobs.]

Your role is lint-owner (instance 2). Yours: scripts/lint_viper.py, scripts/test_lint_viper.py,
scripts/testdata/**, scripts/lint_mutate.py and scripts/lintcmp.py with their self-tests. Never yours: src/,
tests/, any other script. You are the only holder of the lint.

The lint is an allow-list over the Viper the tool emits: it must refuse text the lowering should never write.
A rule that admits more than the real text it was written from is a hole. The boundary: you do not loosen any
rule about an amount, a guard, a kept flag or offset zero; question 505's three conditions hold (the zero
form's branch byte for byte as it is and no existing file newly clean; the owner offset-zero rules untouched; a
rule that could only be written by touching one stops and goes to the orchestrator).

You continue from build/m4.5e2/lint-owner-state.md; read it first, then build/m4.5e2/lint-owner-report-1.md
(your predecessor's plan: rules P1 to P7, the ten zero-form sites, the reference: 0 problem lines over 11,570
files at the base). Settled since (advisor, question 518): Part C's lint builds P1 (the second production for a
range that starts at `offset_of(X) + K`, the upper bound tied to the lower), P2's requires copy (the shape
group: `0 <= K`, `0 <= N`, `(offset_of(X) + K) + N <= len(block_of(X))`), P3 (the partners' offsets, counts,
amounts and guards equal where both exist) and P5 (the two-class tie of a quantifier with a class offset); P4,
P6 and the shapes left unread are pinned as test_listed_admission_* for S9. Facts you asked for: THE OFFSET
FORM ALWAYS WRITES `0 <= K`, a literal K included; A ZERO OFFSET IS DROPPED BY THE BUILDER, so the zero form's
text never changes and `- c` is absent at c = 0; pin BY NAME the `__wf` facts that pass with the offset unread
once P1 admits the row.

WHERE THE REAL TEXT IS (rules are written from emitted text only, never from the S52 fixtures):
- the VIR self-test's output of the il-analyst's proved snapshot refs/tmp/e2-il58, generated locally: run the
  session worktree's build/cerastes-vir-selftest into build/m4.5e2/lint/vir-il58/ IF the worktree's src/vir is
  still at e2-il58 (compare with `git diff --quiet refs/tmp/e2-il58 -- src/vir src/viper`; a fresh il-analyst
  is editing there: if it differs, use the local lane /home/mborland/Documents/cerastes/cerastes/.claude/
  worktrees/m4.5e2-s3-local ONLY when edg-backend's state file says it is free, or ask the orchestrator). The
  cases e2c3b1_* (19: a callee with requires/ensures owns_range and reads_range at an offset, an element atom,
  a structure pointee, a cell beside a reads_range) and e2c3r_* (19: element reads through `*(p ± i)`) hold
  offset text;
- edg-backend's end-to-end probes from C: build/m4.5e2/edg/probe49k/*.vpr with an index, when
  build/m4.5e2/edg-backend-state.md says "PROBE49 KEPT VIPER READY" (it is being produced now).
What does NOT exist yet (the lowering builds it next; your successor gets it): a CALL of a function with an
offset range (call rows, the caller's bound base), loop conjuncts over an offset range, a quantifier with a
base offset and the two-class tie (P5's text). So this instance builds P1, P2's requires copy and P3 on the
callee's text, and prepares P5 as a plan only.

Each rule's proof, all three parts: (1) a refusing twin on REAL text in scripts/test_lint_viper.py (fixtures
under scripts/testdata/part_c/ with their maps); (2) scripts/lintcmp.py against the frozen base lint (a `git
archive` of commit aeffe16c's scripts/ and internal/decisions/ into build/m4.5e2/lint/base-aeffe16c/, made
locally) over the local self-test output AND the probes' Viper: no real file newly refused, every newly clean
line explained by the rule; the old corpus (the regeneration over tests/) is on the box and waits: say NOT RUN;
(3) scripts/lint_mutate.py over the row groups the rule reads, with your classes (an offset dropped from one
bound; the two bounds' offsets differing; the count dropped; the shape line dropped; `<` for `<=`; K swapped;
a partner's offset, count, amount changed): no mutant clean that the previous lint refused, the rule's own
mutants refused, counts in the report. A rule proved only "clean on everything we have" is not proved.
First of all, run the unchanged lint over the new text and report what it refuses today (the reference of the
new shapes).

Hand back when P1, P2 (requires) and P3 are proved on the callee's text, or at about 35 minutes with the state
file exact. Report 2 (build/m4.5e2/lint-owner-report-2.md): each rule, what it checks and what it does not, the
three proofs' numbers, every admission by name (test_listed_admission_*), what waits for the callers' and the
quantifiers' text, every run listed as local (fallback) with its command, the lint's md5, the next free
snapshot name (yours start at e2-lint40; snapshot your files when a rule is proved).
