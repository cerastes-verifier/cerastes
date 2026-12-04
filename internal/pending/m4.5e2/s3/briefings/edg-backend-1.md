[Read build/m4.5e2/briefings/common.md first: it is the first half of this briefing.]

Your role is edg-backend (instance 1). Yours: src/backend/**, src/driver/**, include/cerastes.h, the build
system, scripts/box_lane.sh, scripts/check.sh, the six box lanes with their job counts, the baseline, every
composed snapshot, end-to-end probe, joined proof and flip proof (scripts/regen_vpr.py, scripts/vprdiff.py),
internal/encoding.md and the developer guide's paragraphs. Never yours: tests/, scripts/lint_*,
scripts/testdata/, src/vir, src/viper. Your lane is ~/cerastes-e1e2/edg; you also build `work` for joined
proofs, and nothing builds there during a run.

Read: the plan's sections 3, 4 and 6 and your column of section 8 for Part C; record 0065 items 1 and 7 to 10;
internal/pending/m4.5e2/s2/edg-backend-state.md (the lane recipe) and internal/pending/m4.5e2/s2/box.env (read
it, do not use it: its CERASTES_BOX_ENV names session 2's worktree);
internal/pending/m4.5e2/s2/partC/README.md section 1.

Task 1, Step 0 (plan section 6, item 2), NOW:
- build/m4.5e2/box.env: CERASTES_BOX_DIR=cerastes-e1e2, CERASTES_BOX_PREFIX=cerastes-e1e2-, the capped table
  (il 4, edg 4, work 6, lint 6, audit 4; base 4 while the baseline runs, with CERASTES_BOX_SUM_LANES="base il edg
  work lint", set back to "il edg work lint audit" when the baseline is done) and the window's (32 a lane),
  CERASTES_BOX_ENV naming this file by its absolute path, CERASTES_BOX_QUOTA=capped. THE WINDOW OPENS AT 21:00
  UTC, minutes from now: the orchestrator switches the table to `window` as soon as your box.env exists and
  `date -u` is past 21:00 (write the line "BOX.ENV READY" into build/m4.5e2/edg-backend-state.md the moment the
  file exists). Do not switch it yourself; read the table in force before each run.
- The lanes: `df -h` and `quota -s` on the box first. Earlier sessions' directories are left alone. Ship the
  base (branch m4.5e2-s3, commit aeffe16c) to the lanes il, work, lint, edg and base, `git status --short`
  empty there, rebuild; time one ship-build-run round trip. The audit lane is shipped before its first use, not
  now.
- The baseline before any change to src/: scripts/regen_vpr.py and the VIR self-test's output into the `base`
  lane's build/e2s3-base/; frozen binaries in `work` (build/e2s3-frozen/).
- The other agents wait on you: as soon as a lane is shipped and built, write a line "LANE <name> READY at
  <ref>" into build/m4.5e2/edg-backend-state.md (work FIRST, then lint, il, edg, base), and when the baseline
  and the frozen binaries exist write "BASELINE READY: <paths>" and "FROZEN READY: <path>".
- Report 1: the lanes, their job counts, `df -h`, the quota, the round-trip time, the baseline's counts (files
  regenerated, self-test files and cases), the paths.

Task 2, Part C's encoder half taken up, AFTER Task 1 and without waiting to be told:
- Put session 2's encoder half on this base: src/backend/encode.cpp from refs/tmp/e2-edg30 (the same content as
  internal/pending/m4.5e2/s2/partC/encoder-half-e2-edg30.patch applied to 315cbae4; check that the patch
  applies with `git apply --check` and that the result equals the ref's blob). The gate
  kPointerArithmeticAnnotations stays false.
- Re-prove it neutral on THIS session's baseline (the earlier proof ran against the baseline before Flips X):
  your build; scripts/rejections.py --base identical; regen_vpr.py and vprdiff.py against build/e2s3-base: no
  difference. Snapshot refs/tmp/e2-edg40.
- One fact the orchestrator needs for question 510 (a global array plus a CONSTANT in a `check` or a loop
  invariant; your predecessor's report 5, Q4 and the gate table's row on `g + 1`): on the gate-open tree
  (refs/tmp/e2-edg30o's encode.cpp on this base, in lane edg, single-file `build/cerastes verify` runs only), is
  the PLAIN VALUE form `check(q == g + 1)` and `check(q == &g[1])` over a global array refused by the same
  exclusion (annotation_position()'s const_depth test) as `forall(f, g + 1, 3)` and `sum_to(&g[1], 3)`? Code
  accepts `q = g + 1` from the constant's original expression (const_depth <= addr_const). Say, having READ the
  code, whether that original-expression read can be reused as it is for a `check` and an invariant (what one
  would change, how many lines, what stands behind it in check.cpp), or what blocks it. Do not build it.
- Do NOT yet change the encoder for the offset's VIR shape or for the answers below: the il-analyst defines the
  VIR field first and the orchestrator briefs that task to the next instance. For your state file, these are
  settled with the advisor (questions 508 to 512, each fail closed) and will be that instance's work:
  Q1 `owns_range(k + p, n)` stays refused; Q2, Q3 and Q6 stay refused; Q5 `owns(p[0])` against
  `owns_range(p, 1)` stays refused but with a text of its own (they are the same range spelled differently:
  write the pair with one spelling), not "another count or offset"; Q7 a CONSTANT NEGATIVE offset is refused at
  its C line in an atom's base and in a quantifier's or application's pointer argument (`&p[-1]`, `p + -1`),
  with `p - k`'s home (M8), while the value form (`result == p + -1`) stays item 7's and a symbolic k stays the
  lowering's `0 <= k`; the offset becomes an operand of the range Atom (the base stays the bare Formal).
- Report 2: the proof's outputs, the 510 fact with the lines you read and the probe outcomes, and your state
  file ready for a fresh instance.
