# lint-owner-4 report 9 (S16 s1): handover to session 2

`S` = `build/s16/s1`. **Patch:** `S/lint-owner-4/commit1m-final.patch`, over `refs/tmp/s16-s1-l3` (= Commit 1's scripts). Not applied anywhere;
`$W/scripts` and `lint4-wt` untouched by me. Tested copy: `S/lint-owner-4/wc5/scripts`.

## In the patch
- Finding 1 (Audit L3), narrowed: where a leaf covers the result (`_route_leaf_cover`), every conditional of an `ensures` with else-arm
  `res.v_F` is a routed read; elsewhere only one over a conditional on `res`. `_route_reads_leaf` removed.
- Class `s16-route-then`; testdata `then_cell{,_wrong}.vpr(.map)` (Audit L3's pair; the check changed by hand in the Viper).
- Note 6: `_carrier_clause_problems` (Commit 1's closure moved, unchanged) and `_carried_under_more`, so the tests ablate the new lines only.
- Note 5's rule is NOT in it.

## Ran
- S16 test classes: 32 (31 OK; the mutate COUNTS table, then fixed: 18 of them rerun OK).
- Rule sweep (cover, routing, share sum, grouping) over abc1, ab1, base, c2, a3: 0 problems.

## Not run
`test_lint_viper.py` whole, `test_lint_mutate.py` whole, `lint_mutate --base`, the full lint, the auditors' mutant sets.

## Lines for `internal/notes/m4.8.md`
- lint (Audit L3 note 5, rule dropped): the token's pointer of the `res` block clause turned into the parameter's is clean; Silicon failed
  closed on the one file tried.
- lint (Commit 1's text): refuses the legal `c ? cerastes_owns_block(q) : true` in the `ensures` of a bodiless function with a covered result
  (the accessibility count; base clean; no such test).

## For session 2: Commit 1's routing rule refuses legal contracts (seen on real emitter output, `S/lint-owner-4/guard/u/`)
- `u_leaf.c`, `u_none.c`: `ensures(r, (c ? s->a : *r) == 5)`. Base lint clean; Commit 1's (l3) and the patched lint refuse both.
- Cause: the lowering reads a parameter's field that may be the result as `res == s.a ? s.a.v : 0`; the rule takes that for a link of a
  routed read ("picks a leaf cell of `*r` outside a routed read"). [I] So any such read of `s->a` in an `ensures` is refused, conditional or not.
- Fails closed, lint only; no test or swept file has it. The patch changes nothing there.
