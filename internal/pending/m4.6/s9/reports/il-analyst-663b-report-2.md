# il-analyst-663b report 2 (2026-12-21): the 7 ill-formed pe_ok cases, the `tok` field, a guarded-arm tie case

Only `src/viper/selftest_cases73.inc` edited. Not frozen; Silicon not run (as told). [R] = command output of this session.
- Self-test (`build/cerastes-vir-selftest $S/il-analyst-663b/st2`, rebuilt only that target): "4747 lowering cases written, 1381 rejection cases checked, 0 problems" (was 4746: +1 new case). `scripts/format.sh --check`: 138 files conform.
- Lint on the 8 cases' .vpr (`CERASTES_JOBS=1 scripts/lint_viper.py` over `$S/il-analyst-663b/st2/<case>.vpr`): "lint_viper: 8 files clean", exit 0 [R]. `grep -c "field tok"`: 0 in `pe_ok_tie_through_owning_chain.vpr` and in the new case.
- NOT run: Silicon on the 8 (the self-test only proves check_program + lowering accept them; their well-formedness under Silicon is for test-mutator-663b's rerun). I read the wf requirement of `pe_ok_designation_p_plus_i`'s old Viper only to pick the fix (non-null and `offset + i <= len`).

## What changed in each case (what it tests is kept; each gets the `requires` that makes it well formed, the atom repeated in the `ensures` as the file's other cases do)
- `pe_ok_designation_p_plus_i`: `requires(reads_range(a, 4) && 0 <= i && i <= 4)`, `ensures(reads_range(a, 4) && r == a + i)`.
- `pe_ok_same_root_ensures_value`: `requires(reads_range(p, 2))`, ensures repeats it, `r == (p + 1 != p)`.
- `pe_ok_same_root_ordering_sub`: `p - 1` could not be made well formed (a range gives no elements before `p`), so the case is `p - 0 < old(p)` (the Sub form of ElemAddr, an old operand), under `reads_range(p, 1)`. Description says so.
- `pe_ok_ord_chain_same_root` and `_two_clauses`: `requires(reads_range(p, 4) && 0 <= n && n <= 4)`; ensures `reads_range(p, 4) && p <= r` then `r < p + n` (one conjunction, resp. two clauses with the atom in the first).
- `pe_ok_same_root_requires_range`: the count is the literal 2 (`owns_range(p, 2)`; the old `n` parameter made `&p[1]` unbounded), `requires(owns_range(p, 2) && &p[1] != p)`, ensures repeats the range.
- `pe_ok_tie_through_owning_chain`: no `owning` flag on `A::b` any more (that is what made the program declare `field tok: Bool`: the case had an owning member; [I] the lowering then treats it as a heap program), and the chain is owned by atoms instead: `requires(owns(*a) && owns(a->b->x))`, ensures the same and `a->b->x == old(a->b->x)`. Description updated.
- NEW `pe_ok_tie_in_guarded_arm` (lc): `keep(S *a, int c)`: `requires(c > 0 ? owns(*a) : true)`, `ensures(c > 0 ? (owns(*a) && a->q == old(a->q)) : true)`, written by hand (no marker): accepted by the checker (tie at STRONG polarity in a `?:` arm), lint-clean, no `tok`.
