# edg-backend-c, report 2 (S15 session 1): the copy that adds `const`

**Outcome.** `const_copy_source` (`src/backend/encode.cpp`) now also takes the adjustment that adds `const`: target and source qualifiers are {none, `const`} either way round, nothing else; the other conditions are unchanged. [R]
- `$S/edg-backend-c/probe/add/add_const.cpp` (c++20): `const S m = n;`, `const S m = *p;`, `const S m = c;` verified (3 functions); a store into `n`, `*p` or `s` afterwards leaves `m` as copied.
- The three wrong twins (`add_{var,ptr,const}_wrong.cpp`) fail at their `check` (L8, L17, L24).
- Viper (`probe/add/add_const.vpr`): each `m` has its `exhale .. write / 2` pair, its exits ask and give back `write / 2`, the mutable `n` and `s` give back `write`. `lint_viper.py`: clean.
- internal/encoding.md bullet updated. `format.sh --check`: 166 files conform. No commit, no counsel call.
- **Not run:** any proof run (ruling: the last snapshot of Commit 1 gets one). `src/backend` differs from l2 by this change only.

**The `owning` probe:** `$S/edg-backend-c/own/passed.c` (`void take(CERASTES_OWNING int *p);` declared without a body; `if (p != NULL) { *p = 1; } take(p);`): `leak` at L10 with the base and the new binary, c23 and c++20 (`own4.log`).
An earlier text of the same file, with the body `{ free(p); }` and no `*p = 1`, gave `invalid-free` (L3), `uninitialized` and `leak` in both (`own2.log`).
