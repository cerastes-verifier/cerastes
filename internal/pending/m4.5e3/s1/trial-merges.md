# Trial merges (edg-backend, session 1, Step 0): W's HEAD `104d615009` against each live branch's tip

`git merge-tree --write-tree HEAD <branch>`; nothing written to W. No conflict is inside a function body of
the plan's §1.

| Branch, tip | Conflicts | Kind |
|---|---|---|
| `m4.5e1f` `625f0fa821` | `internal/handoff.md`, `internal/questions.md`, `internal/status.md`, `scripts/check.sh` (the two floors, 5546/1717 against 5615/1792), `src/viper/selftest.cpp` (the include list and the `define_*_cases()` calls) | append points only; at a merge the floors are the sum |
| `s18` `6e9f230c19` | `internal/handoff.md`, `internal/notes/m4.8.md`, `internal/questions.md`, `internal/status.md` | documents only (s18 has planning files and documents) |
| `m5b-keep-written` `365e4e492e` | `internal/questions.md`, `internal/status.md` | documents only |
| `cxx-library` `84d33617e0` | `internal/notes/m8.md`, `internal/questions.md`, `internal/status.md` | documents only |

## `m4.5e1f`'s uncommitted work (read only, its worktree's diff against the merge base `c29229d6fd`)

Code files changed: `src/vir/lower.cpp`, `src/vir/lowered.h`, `src/viper/emit.cpp`, the lint's scripts,
`selftest_cases30/36/37/38/43/108.inc`, `selftest.cpp`. **No change to `encode.cpp`, `check.cpp`, `vir.cpp`.**

- `lower.cpp` (hunks by base line): `struct Fn` 2771; a new block after `is_element_site` 13063; `call_atoms`
  19520-20792 (16 hunks); `stmt` 24500; `function` 36702. **None is in §1's M4.5e3 column** (`call_atoms` is in
  the plan's "others" column). `stmt` and `function` are bodies the plan does not list for either row.
- `emit.cpp` and `lowered.h`: changed by them (268 and 6 lines); they are il-analyst-L's files here, so a
  Part K edit there would need a look.
- `lint_viper.py`: `element_row_at_offset`, `index_row_problem`, `_owned_acc_row`, `lint_offset_calls`,
  `_first_range_of_row`, `lint_offset_loops`, `carrier_ctx_of`, `stepped`, `lint_vpr`, `add_witness`,
  `_lint_vpr_variants`, `_lint_vpr_once`, `add`. None is in §1's column by name. `lint_mutate.py`: `CLASSES`
  (base 388, the line before which the plan puts this row's new classes: an adjacent hunk, expect a conflict
  there), `LEAST_CLASSES`, `call_mutants`, `generate`.
- Self-test `.inc` hunks in 36, 37, 43 do not touch this row's flip cases (`e2c4b_rej_forall_struct_pointee`
  43:6000, `e1e2e_rej_rowparam_of_a_pure_function` 37:916, `e1e2c1_mark_must_init_loop_pinned_fail` 36:2051).

## Again, with the snapshot `be7433fb6e` (`refs/tmp/e3-s1-k1`: five src files, five new tests)

`git merge-tree --write-tree <snapshot> <branch>`; nothing written to W.

| Branch, tip | Result |
|---|---|
| `main` `1d95a36f9e` | clean |
| `m4.5e1f` `87a88f54dc` (its Commits 1 to 3 and main are in; its uncommitted work is documents only) | clean; `lower.cpp` is changed by both, in disjoint places (theirs 2772, 8443, 13110, 19924-21263, 24971, 37241; ours 15788-17207 and 40480-40629, base lines) |
| `s18` `6e9f230c19` | documents only |
| `m5b-keep-written` `365e4e492e` | documents only |
| `cxx-library` `84d33617e0` | documents only |

The lint is in no snapshot yet: `scripts/lint_viper.py` against `m4.5e1f`'s committed lint is still to be tried.

## Again, with k2 `6d94443d792b3f3e2ffb0a2223465325ff7aa72c`

  main 1d95a36f9e: rc=0
  m4.5e1f 87a88f54dc: rc=1 scripts/check.sh src/viper/selftest.cpp
  s18 6e9f230c19: rc=1 internal/handoff.md internal/notes/m4.8.md internal/questions.md internal/status.md
  m5b-keep-written ad34371d50: rc=1 internal/notes/m8.md internal/questions.md internal/status.md
  cxx-library 84d33617e0: rc=1 internal/notes/m8.md internal/questions.md internal/status.md

`m4.5e1f` now conflicts at two append points, as Step 0 said it would: `scripts/check.sh`'s floors (theirs 5691 cases,
1792 rejections; ours 5615, 1795; merged: 5691 and 1795) and `src/viper/selftest.cpp` (theirs includes
`selftest_cases108.inc` and calls `define_least_cases()`, ours 109 and `define_fqk_cases()`: keep both). No conflict
in `lower.cpp`. The merged tree is not built or tested.
