# il-analyst-f report 1 (M4.7 session 5): Part N1, `owns(*n)` alone in the other clause list (question 802), in `n1-wt`

**Outcome.** Built in both layers; no row turned out wrong, so the fallback is not needed. The create and destroy shapes verify (C23, C++20), and every other lone form is refused. The four pre-registered files and their two twins give their predicted verdicts and lines, unedited. No existing Viper changed. No decision is needed from you.

## Change [R]
- `n1-wt/src/backend/encode.cpp`, `atom_beside_instance`: a list whose `instance_args` is empty licenses one `owns(*n)` of the other list's place (+4 lines; the refusal text updated).
- `n1-wt/src/vir/check.cpp`, `instance_rules`: `owns_place`, then `licenses` (same list, before the instance) or `licenses_alone` (other list, this one holds no instance); a second lone atom is refused.
- `selftest_cases85.inc`: 6 lowering cases (`place_instance_create_destroy`, `_create_entry_false`, `_create_after_false`, `_destroy_after_false`, `_destroy_twice`, `_create_over_old_list`) and 8 `placerej_alone_*` (reads, guarded, other parameter, other atom, twice, beside plain instance, beside result instance, getter).
- `internal/encoding.md`: il-analyst-e's `encoding-text.md` merged in with the widened rule. `$S/il-analyst-e/rows.md`: new section for the lint owner (separation row demanded per list).
- `lower.cpp` not touched: its rows already follow the list.

## Rows of the instance-free list (condition 3) [R]
`$S/il-analyst-f/st/place/place_instance_create_destroy.vpr`; methods `make` (L114), `destroy` (L165), `run` (L207).

| Site | Lines | What is printed |
|---|---|---|
| create's call in `run` | L216-L222 | the cell: not null, shape, bounds, `perm == write` on value and init, initialized, shape of the value |
| | L223-L227 | the liveness lend of the cell's block |
| | L228 | `f_make__6(..)`. **No separation row, no `perm(P_nodes__0(..))`, no instance liveness row** |
| destroy's return | L191-L198 | the same atom rows over `p_n__0`, and `perm(lvloc(block_of(p_n__0)).lv) >= amt_0` |
| | L199 | `*n == NULL && old((V == V) ? pg_nodes_count__2(V) : 0) >= 0` |
| | L200-L203 | `label l_end`, then `forperm t [t.tok] :: false`, `forperm x [P_nodes__0(x)] :: false` (**no exemption**), `.. P_stack__1 ..`. **No separation row, no `exm_P*` snapshot, no `perm <= write`** |
| for contrast: destroy's call | L240-L242 | separation row, then the two instance rows |
| for contrast: create's return | L151-L160 | separation row, instance rows, `exm_P0__0 :=`, getter frame row, `perm(P(exm)) <= write`, `forperm x :: x == exm_P0__0` |

## Proof [R]
- Self-test: 5137 lowering cases, 1558 rejection cases, 0 problems (re-run after `format.sh`). The 16 `place_instance_*` cases: 16 passed under Silicon (`il-analyst-f/place-run.log`).
- Programs under Silicon (`il-analyst-f/tests`, `run.txt`): `ensures_only`, `requires_only`, `create_destroy` verified; `ensures_only_no_store` permission, `requires_only_no_dispose` leak, false `check` at create's entry and after each call, `destroy` twice and unfold after destroy (`permission`), create over a one-node list the caller holds (`leak` in `main`); both modes, all as expected (22 runs, the leak pair from a second run after I made the old list non-empty).
- Rejection programs, no-Silicon hook: 8 `reject_alone_*` in both modes, all `unsupported_annotation`.
- All of `part-n-tests` through the hook (154 runs): every rejection pin matches, including `reject_call_argument` and `reject_predicate_loop` (their extra lines are gone). Only `passed_on.c` and its twin in C++20 differ (the known `*&*n`).
- No change: 104 other place programs emit the same Viper as il-analyst-e's binary (the 8 new ones are the lone-list files); 1230 `pred_*`, `own_list_*`, `verifast/*` Viper files and maps against `k1/vpr`: 0 differ or missing; self-test against `k1/st`: 0 changed files. `pred_*`/`own_list_*` rejection tests: 420 of 422 runs OK; the other two are `own_list_strict_owner.c`, which my script ran without its `--strict-owner` (run with it in C23: its 7 lines).
- `format.sh --check`: 152 files conform.

## For you
- My new programs are not pre-registered. I set two groups of their lines from the output: the atom refusal stands at the contract's first instance, not at the atom (as the existing refusal does); a leak in `main` stands on the closing brace. If they are to land, they are `$S/il-analyst-f/tests/{,negative/}pred_place_{create,destroy,reject_alone}_*.c` (generator `gen.py`); the four pre-registered ones there are unchanged copies.
- Still open from before: `passed_on.c` and its twin in C++20 (a correction of new tests, as the advisor's addendum says).
- Not run: lint, mutation lane, `check.sh`, audit; a Silicon test of the function-type conversion of a place-instance function (record item 13; advisor addendum, Commit 7's set).

No process of mine is left.
