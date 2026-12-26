# edg-backend-c, report 3 (S15 session 1): `unfreeze.py` for the array's call and the back edge's guard; encoding.md

**Outcome.** Items (1), (2) and (4) done; (3), the `l3` proof, waits for your word. `tools/unfreeze_test.py`: 55 ok, 0 failures (`$S/edg-backend-c/unfreeze_test.log`). No commit, no counsel call, no proof run. [R]

## (1) The call (`tools/unfreeze.py`)
- A freeze is now: scalar `exhale`s and `fz_arr_T(r, N)` calls behind their `internal` rows. **A quantified `exhale` is no freeze.**
- A call is taken only when: `N` is the count of the allocation of the array at `r` (`v := alloc_arr_..(N)`, or `ensures len(member(..)) == N` of the structure's allocation); the two rows in front name the same `r` with the same `N`; its map row is `internal`.
- The method is removed only as its exact text with the empty body and `decreases`, with an empty line before it (so no trusted tag), its map rows all `internal`, at least one call, and every call of it removed.
- Wrong variants that stay differences: `N-1`/`N+1` (local array, structure's member, and in call and rows together), another array of the same method and count, an unknown array, the other type's method, a dropped call, the old quantified form; a method with a statement, without body, under a trusted tag, with an `ensures` at `write` or dropped, without any call, beside a call that is no freeze; call or method rows not tagged `internal`.

## (2) The guard at the back edge
`assert [H ==> ]((c != R && ..) ==> (perm(c.f) >= aw_..))` loses the guard only when every `R.f` is a scalar leaf of a local frozen above and each left side is the row's own pointer. Pairs `unfreeze-real/{alias6,alias7}` explained.
Wrong variants: a cell of no frozen local (alone or added), `==`, another pointer, a non-comparison, another bound, a guarded row before the freeze.

## Pairs
`unfreeze-real/` regenerated: `sw2` with the tree's lowering as of 12:25 local (il-analyst-d's `fz_arr_` form), `alias6`, `alias7`; explained, maps included. The maps name `unfreeze-real/src/`. il-analyst-d's report was not yet written: if the method's text or the call's shape changes after this, `unfreeze.py` reports it (fail closed) and needs the same change.

## (4) internal/encoding.md, "`const` objects"
The owning gate's sentence (replaced in report 1's round), the array leaf's `fz_arr_T`, "Constant expressions" (`case`, `static_assert`, array bound, as record item 2 now says), the C++ copy.
