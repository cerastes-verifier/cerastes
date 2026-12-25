# il-analyst-V, report 1: K2 in the VIR, the checker and the emitter (2026-12-25, S14 session 2)

## Outcome
Done and building [R: `cmake --build` exit 0, last at the tree before il-analyst-L's `lower.cpp` edits]. No existing program changes: the regeneration is identical to
`base/vpr` in every `.vpr` and map (16,516 files; only `MANIFEST` and `.regen.lock` differ) [R: `diff -rq`], the self-test's 5,367 lowering files are identical to
`base/st` and 1,684 rejection cases run with **1 problem, the expected one** (below) [R]. No Silicon run. No counsel call.

## What stands [R]
- `src/vir/vir.cpp`, `vir.h`: `kept_walk` names a K2 walk (`user_predicate`, `links` = the predicate's one link) beside K1, whose tests are unchanged without a clause.
  Accepted, positively: the loop has `keeps`; `is_walkable_user_predicate(I)`; cursor an unmarked `Local`, address not taken, of I's parameter's structure; each assignment
  `v = v->m` (m the predicate's link) or `v = x` (x a local of the body declared `= v->m`); calls, stores, jumps, inner loops as K1; a written `unfold I(x)`, x the cursor or a
  local the body or step declares; a written `fold I(cursor)`; no inserted `unfold`, no other `fold`/`unfold`. No new `KeptReject` value.
- **The one definition** of the predicate test is `vir::is_walkable_user_predicate` (`vir.h`); edg-backend's `walks_user_predicate` already calls it.
- **Walkers:** `vir::keeps_conditions(stmt)`; the clause is now visited by `collect_local_uses` (so the give-back's place counts its variables), `each_stmt_expr`, `calls_in_stmt`,
  `literals_in_stmt`, `read_only_in_stmt` (vir.cpp), the function-pointer pass (record 0076) and the read-only-block pass (record 0075) (check.cpp).
- `check.cpp`, `keeps_clause` (replaces the blanket refusal). Accepts only: a loop `kept_walk` names as K2; `when`, `then` Bool; each application a getter whose `requires` is exactly
  one instance of the walked predicate, over the cursor; each maximal getter-free non-literal part of integer (no function pointer), `bool` or sequence type, of the listed
  node kinds, and exactly the next of `ghosts`, each once; over a getter's value only the listed operations; each `whole` entry a getter application once in `then`, never in `when`.
  The conditions are then checked as an invariant's (`in_keeps_` skips the invariant's "instance written before" rule, which the rules above replace).
- `src/viper/emit.cpp`: a second map entry on a line only as K2's script `fold`: `fold.failed[assertion.false]` (`fold`) and `fold.failed[insufficient.permission]` (`leak`).
  `lowered.h`, `lowered.cpp` unchanged (session 1's wands, `forperm` binders, `old[lhs]`, `more_checks`, `Unfolding` suffice).
- **Give-backs:** K2 takes part unchanged. On `b2_push_all.c` with its clause, through the real front end, `G` stands behind `CERASTES_FOLD(nodes(n))` and the `break` carries the step,
  as the planning's Viper has them [R: `il-analyst-v/p/b2_push_all.out`: lowering's then "not built" errors at lines 55, 60, 66]; `b1_count`'s `G` at the loop's closing brace.

## Probes (`il-analyst-v/p/`, before il-analyst-L's lowering: "passes" = reaches lowering, so reader, `kept_walk` and `check_program` agree) [R]
Passes: `CERASTES_KEEPS()`; ghosts only; `cerastes_whole` twice; `?:` over getters; a shared getter-free text; conversions; `!` and `-`; `(bool)` of a getter; ghost sequences;
`v = x` through a body local. Refused by the reader or the encoder with `unsupported_*`, no internal error: a two-link step, `CERASTES_UNFOLD(nodes(n->next))`, a second list pointer
stored in the loop, `cerastes_old_value(i)`, `cerastes_old` of a pointer.

## Emitter, printed once (`il-analyst-v/emitprobe.cpp`) [R]
Wand with conjuncts, `package` with a script, `apply`, `perm(w)`, `forperm` with `Ref`, `Int`, `Bool`, `Seq[Int]` binders, the two marked ids on one line: the planning's forms.
Two differences from the planning's text [R]: `pgw_<g>` prints an empty `decreases` line between `requires` and the body (the printer's rule for every function; the lint's
"exact body" must include it), and a side with three conjuncts prints nested parentheses. **Not run in Silicon** by me.

## For the others
- **il-analyst-L:** the `lower.cpp` walker table and the case text are at the end of `il-analyst-v-ready.md` (yes: `escapes_in_stmt`, `stmt_touches`, `collect_global_uses`).
  `s14c_reject_loop_with_a_keeps_clause` must expect "a `CERASTES_KEEPS` on a loop that is no kept walk over a user's predicate"; the head-unfold twin passes unchanged.
  New reject cases his files could hold, one for each `keeps_clause` report: a getter over another pointer; a memory read as a part; `ghosts` not matching; a `whole` entry in
  `when` / twice / not in `then`; a K2 walk with `v = v->other`.
- **Audit F:** `check_program` cannot see a `whole` that some later pass emptied while copying the clause (`cerastes_whole(g(v))` would then silently read as `g(v)` at the passed
  node). No pass copies a clause today [R: `whole` is written only by `read_keeps`, `encode.cpp`]. A backstop needs a mark in the expression itself; not built.

## Files
`src/vir/vir.h`, `src/vir/vir.cpp`, `src/vir/check.cpp`, `src/viper/emit.cpp` (formatted with the pinned clang-format). No process of mine is left.
