# il-analyst-l-b report 2 (S15 session 4): Part P's lowering is whole (marks [R] run here, [I] inferred)
Patches: `il-analyst-l-b/part-s.diff` (over 5ce420dd50) and `il-analyst-l-b/part-p.diff` (over part-s.diff); together they give the working `lower.cpp`, `selftest.cpp`, `selftest_cases112.inc` byte for byte [R private index]. Check them again if anybody edits these three files after me.
## Built (lower.cpp)
- `gp == K` over an array: `binary()` marks the operand (`designated_name`: `&K[0]` of a read-only array beside `Deref(GlobalAddr gp)` with `gp->target == K`, `==`/`!=`, contracts only); `elem_addr` lowers that node alone to `loc(GB_K(), 0)`, no row. Code and invariants unchanged. Scalar/structure: no change.
- A lend through `gp` (record item 11, all blocks the callee holds): `gp_lend` = a `reads` place formed out of a pointer global with a read-only target, by element/member steps, the callee holding a read-only global. Cell: `perm(..)` less every group the callee holds. Range: the row `count <= 0 || (block of gp's value differs from each held block)`; an empty range's liveness amount takes the same own amount (else exit 3 [R]).
- `program_start`'s value row, the groups, `cerastes_owns(*gp)` (existing row): no change. One liveness row per block in every clause list of the drafts and self-tests [R lvcount.py].
## Row texts for the lint (record item 13)
- range: `assert (t__3 <= 0) || ((block_of(loc(GB_gp__2(), 0).v_ptr_int) != GB_K__0()) && (block_of(..) != GB_K2__1()))` (under `g ==>` for a guarded atom); an array block prints as `GB_K__n()`, a scalar or structure as `block_of(loc(GB_N__n(), 0))` [I for the second].
- cell: the existing amount with `perm(lv) - ((lvloc(..) == lvloc(GB_K())) ? (write / 2) : none)` and the same for v/d, one term per held group.
- message (one held block, gp's own): "lends `gp`'s object to `f`, which also holds the `const` object `K` that `gp` points to: write `gp == K` in its contract instead" (`&K` for a cell block). Otherwise: "... also holds the `const` objects `K`, `K2`, one of which `gp` may point to: write which object `gp` points to in its contract instead" (my words: the record fixes none).
## Runs [R]
- Self-tests: 33 new cases (9 `str_result_*`, 24 `const_ptr_init_*`) + 20 new rejections; Silicon: 33 passed, 102 s at -j 2. Generator: 5971 lowering, 1915 rejections, 1 problem = `rosg1rej_k12_ptr_global_target` (question 1540). The base's 11876 files byte-identical.
- 19 source probes (`il-analyst-l-b/p`, `q`): every lend into a held block is `permission` (own place, argument, `gp + 1`, `&gp->y`, member array, empty range, `gp = q` of `K2`, `owns(*gp)`); every moved/non-holder twin verifies.
- After Part P: 1245 test files (all naming a string contract, all `const_*`) regenerated: 3728 `.vpr`/`.map` files byte-identical to the base, 0 differ.
## Limits left, all fail closed
1. `cerastes_live(p)` with `gp` to a holder: exit 3 [R q/live_gp]. Not a "read atom" of the record, not widened; one line would give it `permission`.
2. `const int *q = gp; rd(q)` to a holder: exit 3 [R]; the base does the same for `q = K` [R q/bk].
3. A structure with array members lent through `gp` (`reads(*p)`): not identified, exit 3 expected [I].
## For others
- test-mutator: `const_ptr_init_global.c`'s `get()` needs `gp == K` in `requires`: without it `return gp;` is `lifetime` (the target is unknown), right per item 11 [R]; with it the file verifies [R].
- The encoder refuses `cerastes_reads_range(gp, 3)` in a contract, so a range lend is always by argument [R p/r3].
## Counsel
No calls.
