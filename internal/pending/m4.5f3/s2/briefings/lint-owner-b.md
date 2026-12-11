# lint-owner (a fresh instance), M4.5f3 session 2: the lint and Part B's new Viper shapes

Read first: `build/m4.5f3/s2/briefings/common.md` (rules for every agent; **your share: 1 verifier run**: the lint's
own `java`); session 1's `internal/pending/m4.5f3/s1/briefings/lint-owner-1.md` (your role and files) and the state
`internal/pending/m4.5f3/s1/state/lint-owner-state.md`, reports `internal/pending/m4.5f3/s1/reports/lint-owner-report-2.md`
to `-4.md` (item 19's sequence rules SQ1 to SQ6, the AL and A2r fixes, the source-mutation harness
`internal/pending/m4.5f3/s1/tools/lint/srcmut2.py`); the audits of the lint `internal/pending/m4.5f3/s1/audits/
auditor-report-2.md` (AL) and `-4.md` (A2r); **record 0074** items 8 to 11 and 19, and record 0067 (the lint).

**Your files:** `scripts/lint_viper.py`, `scripts/viper_tokens/`, their tests (`scripts/test_lint_viper.py`,
`scripts/test_lint_mutate.py`, `scripts/test_viper_tokens.py`) and their testdata (`scripts/testdata/`). Role name
`lint-owner`: reports `build/m4.5f3/s2/lint-owner-report-<k>.md`, state `build/m4.5f3/s2/lint-owner-state.md` (new).

**Why now:** Part B (record 0074 items 8 to 10) makes the encoder write Viper shapes the lint has not seen: a `pg_`
getter function of type `Seq[Int]` with its implied `ensures sq_in(result, lo, hi)`; `hva_` ghosts of type `Seq[Int]`
and `old(...)`/`old[lh_k](...)` of a sequence getter in a loop invariant and an `ensures`; `sq_len(pg_...(v))` on a
loop's and a function's `decreases` line; item 10's rows between two instances of one user predicate in a loop
invariant (the pair row `(a != b) || (a == null)` and the counted held row `perm(P(b)) >= ((a == b) ? 2 * write :
write)` or the shape S60 (c) used). The plan's proof before Commit 2 is "both lint commands 0 refused" over the
regeneration and the self-test outputs, and no lint change ends a session unread.

## The work

1. **Now, before any Part B code exists:** run the lint over S60's hand-written fixtures that carry these shapes
   (`tests/viper-smoke/memory/s60_a_*.vpr`, `s60_b_*.vpr`, `s60_c_*.vpr`, `s60_e_*.vpr`; they are in emitted form,
   but written by hand: a refusal of something the encoder will not write is noise, say which), and list, rule by
   rule, what the lint would refuse among the shapes above, with the rule's name and line in `lint_viper.py`. Confirm
   (the orchestrator found none) that no committed file under `scripts/testdata/` is a copy of F3's four files
   (`pred_loop_pair.c`, `pred_loop_pair_alias.c`, `pred_loop_pair_back_edge.c`,
   `pred_loop_back_edge_two_chunks_dropped.c`) or would change with them. Report as `lint-owner-report-1.md`.
   **Change nothing yet.**
2. **When the orchestrator sends the first emitted `.vpr` of each shape** (the il-analyst's): lint it; for each
   refusal of a shape the record allows, propose the rule change (positive identification: the exact shape, nothing
   wider) and build it only on the orchestrator's go, each with its twins in `test_lint_viper.py` and a mutation
   battery (`srcmut2.py`); the regenerated committed maps (if any change) only as the plan's F2/F3 allow.
3. **At the gate** (the orchestrator says when): the lint over the regeneration and over the self-test outputs, both 0
   refused; `test_lint_viper.py`, `test_lint_mutate.py`, `test_viper_tokens.py` with the token corpus
   (`CERASTES_TOKEN_CORPUS=<vpr dir>:<selftest dir>`), once each.
