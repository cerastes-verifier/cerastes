# lint-owner-c, report 2 (S15 session 1, 2026-12-25): RO5 lets a store pass behind its own row

## Outcome
Done. The 8 tests' texts are clean; a store through a read-only block's address without its own full-permission row is refused as before. In `$W/scripts/`, not committed, on top of `383163a5db`. Not reviewed. [R]

- Diff (`git diff HEAD --` the four files; `lint-owner-c/ro.diff`), sha256 **8ab87bd418501f33f2ef0995230228896348791dcbab00639653d847adb4a24e**
- `lint_viper.py` b6e1a787..., `lint_mutate.py` b21df430..., `test_lint_viper.py` e81d493f..., `test_lint_mutate.py` 71a5cf1a...
- New, untracked: `scripts/testdata/ro_cast/{temporary,local}.vpr{,.map}` (2086d950/0e109ed6 local, b291f272/e35f89d3 temporary)
- The other modified scripts in the tree are not mine.

## The rule as built [R: `ro_store_behind_its_row`, called from `ro_body`'s store branch]
A field store whose receiver is tied to a tagged block passes only if ALL hold: the receiver is a bare local; the left side does not name the block itself (`GB_K`, `ga_K`); the field is `v_T` or `d_T`; for `v_T` the line directly above (blank and comment lines skipped) is exactly `assert !((perm(L.v_T) != write) || (perm(L.d_T) != write))`; for `d_T` the line above is the `L.v_T := ..` store and the one above that is the row; the row's position map has exactly one entry, `assert.failed`, `permission`. Without a map: refused. Nothing may stand between, so no reassignment, block or label can. `lv`, `tok`, expression receivers, `exhale`, `inhale`: as before. `lint_read_only` takes the map entries by line (new parameter).
Real texts (the 14 stores, and probes: `+=`, `++`, `--`, `<<=`, a call result, `?:`, a division) all have the row directly above the pair; checks of the value stand above the row.

## Copies and fills through a cast (your question) [R: probes `lint-owner-c/probe/cpy.c`]
`memcpy`, `memset`, `strcpy` onto a `const char` array through `(char *)` are METHOD CALLS with a cast pointer, not field stores: the committed lint already accepted them, and so does this one; the callee's precondition asks `write`, which Silicon refuses [I]. `memcpy` through `(int *)` is refused by the front end (`byte_range`). No `copy_arr_*`/`zero_arr_*` onto a block: arrays are not assignable and the structure casts that would reach one are refused [I]. So no rule was added for copies or fills.

## Evidence on these files [R]
- edg-backend-f's `run.sh` (a copy, output in my directory), regenerated with the current `build/cerastes`: 387/387 written, **387 files clean**.
- `lintcmp --strict-lines`, committed lint against new: `merged/vpr` 16972 + `merged/st` 5497 = 22,469 files, 0 newly refused, 0 new lines, 0 gone.
- Seven new classes `ro-cast-*` over the 387 texts: 154 mutants on the 14 stores (row dropped 14, weakened 70, another local 14, another field 14, local assigned between 14, category 14, receiver an expression 14), **0 accepted**.
- Both suites whole: `test_lint_viper` 3150/3150, `test_lint_mutate` 180/180, 0 failures (`suites3.log`).
- Five conditions removed one at a time (block address, flag without value, row text, adjacency, map entry): `ReadOnlyCastStoreTests` fails on each (`removed2.py`; run before the class names moved inside `lint_mutate.py`'s tuple, which the tests it runs do not read).

## Choices to look at
- The seven class names stand at the FRONT of `lint_mutate.CLASSES`: every family is a slice of that tuple and a test pins `LEND_CLASSES` as its end.
- Stricter than your text: the block's own address local is refused even with a row; a lone `d_T` store behind the row is refused.

## Owed, not my files
Record 0078 item 13, one sentence: "RO5 lets one store through a read-only block's address pass: a field store through a local tied to it, directly behind that store's own full-permission row, mapped `permission`."

## counsel calls
None. Processes left running: none. I stopped one superseded suite run of my own.
