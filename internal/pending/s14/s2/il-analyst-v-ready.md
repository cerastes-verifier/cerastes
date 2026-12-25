# il-analyst-V: header and first `kept_walk` for K2 (2026-12-25 14:11Z; builds)

## What stands now (builds with the whole tree)
- `vir::kept_walk` / `vir::kept_walks` (`src/vir/vir.cpp`) return K2 walks: `user_predicate == true`, `predicate` = the user's predicate,
  `links` = { the one link's member index }, `cursor`, `instance`, `clause`, `loc`, `number`, `enclosing` as for K1.  The clause is `walk.loop->keeps`.
  Accepted K2, positively: the loop has `keeps`; `is_walkable_user_predicate(I)`; cursor is an unmarked Local, address not taken, of I's parameter's
  pointee; every assignment is `v = v->m` (m the predicate's link) or `v = x` (x a body local declared `= v->m`); calls / stores / jumps / inner loops as K1;
  written `unfold I(x)` with x == v or a local of body/step, written `fold I(v)`; no inserted `unfold`; no other `fold`/`unfold`.
- `vir::is_walkable_user_predicate(const Function&)` (`vir.h`): for the reader (edg-backend: `walks_user_predicate` in `encode.cpp` should call it for
  its predicate part, so one definition).  It adds that the link member points to the parameter's own structure.
- `kept_walk` of a user's predicate without the clause: `predicate` (unchanged).  List predicate with a clause: `keeps_clause` (unchanged).
  No new `KeptReject` value.
- `emit.cpp`: a script `fold` line with `more_checks` is accepted only as the two marked rows: `check` = {viper_id `fold.failed`, expected_reason
  `assertion.false`, category `fold`}, `more_checks` = one {`fold.failed`, `insufficient.permission`, category `leak`}.  Every other line with a second entry is a problem.
- `lowered.h` / `emit.cpp` from session 1 already hold wands whose sides are `and_` chains (leftmost a `PW_` PredAcc), `for_perm_wand` with any `LType`
  binders, `old_(e, "lhs")`, `Unfolding` for a `pgw_` body.

## Still to come (same files)
`check_program`: **it still refuses every loop with a clause** until my next step (within about 45 min); il-analyst-L's lowering can be written and built now but not run on a clause program before that.

## Update 14:14Z: check_program now accepts a K2 clause (build exit 0)
- `check_program` no longer refuses every clause: `keeps_clause` in `check.cpp` accepts it only on a `kept_walk` K2 loop with item 11's shape (anything else: a check problem, i.e. internal error).
- **The encoder still refuses** (`read_keeps`, "not built yet"): edg-backend lifts it, and must also refuse, as `unsupported_annotation`, a loop with a clause that is no kept walk (`vir::kept_walk(f, loop, &why)` once the whole body is built), or the user gets an internal error.
- `vir::keeps_conditions(const Stmt&)` (`vir.h`): `{when, then}` or two nulls; use it in every lower.cpp walker over a loop's `invariants`/`measure` that collects variables, calls, literals or read-only globals (list in my report).
- The vir.cpp walkers `collect_local_uses`, `calls_in_stmt`, `literals_in_stmt`, `read_only_in_stmt` and the internal `each_stmt_expr` now visit the clause.

## lower.cpp walkers over a loop's `invariants` / `measure`, and the answer for `keeps` (il-analyst-L)
Add with `for (const Expr* c : vir::keeps_conditions(*s))`.
| lower.cpp (line at HEAD) | function | visit `keeps`? |
|---|---|---|
| 5366 | `escapes_in_stmt` | yes (uniformity; the reader lets no struct member through today) |
| 26585 | `stmt_touches` (the `While` case) | yes (a getter application) |
| 32229 | `collect_global_uses` | yes (uniformity; fail closed) |
| 31329 | `loop()`: lowering of the invariants | no: the clause is lowered by the K2 rows |
| 31399 | `loop()`: the measure | no |
| 14646, 34658 | `nothing_runs`, `do_once` (`do ... while (0)`) | no: check_program refuses the clause there |
| 8905 | `has_loop_block_site` (`loop_block_atoms`) | no: no atom in a clause |
| 5098, 32455, 32482, 34060, 34151 | walkers over `expr`/`addr`/stores/assignments only | no |
Every caller of `collect_local_uses` and `calls_in_stmt` sees the clause already.
Self-test: `s14c_reject_loop_with_a_keeps_clause` must now expect "a `CERASTES_KEEPS` on a loop that is no kept walk over a user's predicate"
(the program is unchanged: a K1 walk with a clause); `s14c_reject_head_unfold_in_a_loop_with_a_keeps_clause` passes as it is.
