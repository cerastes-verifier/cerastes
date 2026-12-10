# Audit A2r (M4.5f3 session 1): the scoped re-read of Audits A's and AL's fixes, 30 minutes (45 at most)

You are the soundness-auditor (read-only). Never call the `advisor` tool. Write nothing but your probes, under
`/tmp/claude-1000/` (name the directory in your report; the orchestrator copies it into `build/m4.5f3/s1/audit-a2r/`).
At most 4 concurrent verifier or lint runs, and none while a `run_tests.py` or `viper_mutate.py` run is active (gate on
it in your script: the test-mutator's run on frozen/a2 is going on as you start). Stop every process you start.

**Scope: the fixes only.** Audit A (`build/m4.5f3/s1/auditor-report-3.md`) and Audit AL (`auditor-report-2.md`) read
Part A and the lint in full and found no blocking item; this round reads only what changed to answer their should-fix
items:
- `git diff refs/tmp/f3-a refs/tmp/f3-a2 -- src/` (snapshot A2 = `82f34be6e489ecee4754b7ba58041451f070ecfa`, checked out in
  the audit worktree `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3-audit` with its frozen binaries
  `build/m4.5f3/s1/frozen/a2/` in `build/`; `. build/env.sh` there): **SF1**, the R4a pass of
  `src/backend/annotation_checks.cpp` now knows the four `cerastes_seq_*_` routines (`is_sequence_header_routine`, by name
  and by their declaration in the real `<cerastes.h>`), so a type in code built from the header's macros alone is
  refused as `spec_call_in_code` (`cerastes_forall` and `cerastes_old_value_` deliberately untouched: record 0074 item 2,
  "Listed limit"); **SF2**, `seq_shape` in `src/backend/encode.cpp` requires the tag parameter and its pointee unqualified.
  The edg-backend's report: `build/m4.5f3/s1/edg-backend-report-8.md`.
- `git diff refs/tmp/f3-al refs/tmp/f3-a2 -- scripts/lint_viper.py scripts/test_lint_viper.py`: Audit AL's S1 (membership
  `in` outside the block: per line, the count of `in` words equals `let` plus `unfolding` words), S2 (any `__wf`
  `requires` that applies no `hva_` ghost and names a `Seq[Int]` formal or an `sq_` identifier is refused unless it is
  exactly the function's own range line; `requires false` stays the S9 admission, now pinned), S3 (test evidence). The
  lint-owner's report: `build/m4.5f3/s1/lint-owner-report-3.md`.

**Attacks:** (1) SF1 must not refuse what the excusal of record 0074 item 2 admits: the macros' own `typeof` copies
inside an annotation and inside a `pure` body (nested macros, `cerastes_old_value` operands); and it must refuse the
header-only forms in every code position Audit A listed (its probes `build/m4.5f3/s1/audit-a/p/t5_hdr_*.c`,
`c4_noexcept_xx.c`); a user's own routine of the same name (not the header's) must not become a specification routine
by name alone. (2) SF2: the lookalike is refused, the real type with a `const` sequence still accepted, typedefs of the
real type still read. (3) The lint's S1 and S2: hand-written Viper that the new rule accepts while holding a membership
or a `__wf` fact the encoder never writes, and real emitted text it refuses (`build/m4.5f3/s1/a2/vpr` holds the final
regeneration's sequence programs: lint a sample). (4) Nothing else changed in `src/` or the lint between the
snapshots (`--stat`). Lead with the verdict (blocking / should-fix / notes), each item with file:line or probe and [R]
or [I].
