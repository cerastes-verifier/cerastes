# lint-owner-d report 1: Part N1's lint (record 0076 items 13 to 16), 2026-12-23T18:02Z

## Outcome
Built; suites green on the final code (`lint_viper.py` sha256 e86788842876). Not run: Silicon, `run_tests.py` tests, `test_run_tests.py`, `test_viper_tokens`, `viper_mutate.py`.
- `test_lint_viper` whole in 6 shards: 2,845 tests OK; `test_lint_mutate`: 129 OK; `--check-headers` 12600 ok [R: `lint-owner-d/shards2/`].
- k1 corpus (`k1/vpr` 14,926 + `k1/st` 5,121 files): 0 problem lines [R: `lint-owner-d/final.log`]. On the round before Audit N's fixes also set-compared with the lint of HEAD: no line new or gone [R: `cmp.log`].
- Hand mutants of 8 existing `pred_*` files: none that the old lint refuses is accepted [R: `loosen.log`].
- Part N1's Viper (142 files: il-analyst-e/-f's cases, part-n-tests) lints clean [R: `run4.txt`; before patches for Audit N].

## The rules (all by positive identification)
- A place value `<cell>.v_ptr_T` is read only for methods that hold one or call one (`place_values`); in every other method the old refusals stand.
- Contract: one instance in the list, the whole `owns(*n)` (`acc(n.v)`, `acc(n.d)`, `acc(lvloc(block_of(n)).lv, amt)`) before it, no other atom; the other list: that `owns` alone, or no atom. `T` must fit the predicate's own cells and links.
- Separation row demanded at each call (callee's `requires`) and each exit (`ensures`: each `goto l_end` and the fall-through): cell's row, then separation (on `lvloc`), then held row; at an exit the snapshot after them.
- Snapshot `exm_P<n>__0`: its `var`, the return rows, the two leak rows, nowhere else; leak rows exempt and bound it, never a re-read.
- Getter guard `v == v`, framing row, measure, `__wf` row `.. ==> (h == h)` over the same values.

## Audit N should-fix 2 (all three accepted, each with a test and wrong neighbour)
Non-null predicate at `&v->m`; place over `int **` (any `v_ptr_` cell); a place function with a string literal (a holder's return rows now pass over a PLACE snapshot line only). Over his 511 files: 24 lines left [R: `audit.txt`]:
11 are the older `pg_..__wf` refusal (HEAD's lint refuses it too, checked q04, p03; his note 8), 13 are a43-a45, l01, l02, l06, l07, c39, e04 (the two-lists forms) and c40.

## For the orchestrator
1. **c40 (not in your list, left refused):** a getter over a PLAIN parameter `a` in a contract with `nodes(*n)` emits the guard `a == *n`, whose `__wf` row the lint does not read. The record names `g(*n)` only; the encoder emits it (his run: `permission`).
   I would have the encoder refuse it, as should-fix 1's forms; if the record names it instead, the lint needs the row and a verify/must-fail pair. [I: a variant with `a == *n` in the `requires` would verify and hit the lint.]
2. **Separation row at a return** (his should-fix 3): the lint demands it, so a dropped row is refused without a test; a test can still pin its text (e20, d11, h04).
3. Limit: for a struct predicate with no link over itself anywhere, the lint checks only that the cell is a `v_ptr_struct_*`.

## Mutants
13 classes `place-*` (`lint_mutate.py`, scope `contracts`): 265 mutants over `testdata/q76_place/` (7 units), 0 accepted. Two are refused by older rules' messages (`place-live-unguarded`, one `place-unit-amount`).

## Files (for your `git add`)
`scripts/lint_viper.py`, `scripts/lint_mutate.py`, `scripts/test_lint_viper.py`, `scripts/test_lint_mutate.py`, `scripts/testdata/q76_place/` (new, 14 files). Diff (tracked files): `lint-owner-d/n1.diff`. No process of mine is left.
