# test-mutator-f report 2: the tests of the wider rule (any two integer types of one width) (M4.7 session 2)

**Outcome: done. 10 new files under `tests/memory/` (`static_local_ext_sign_*`, `negative/static_local_ext_reject_sign_*`).
All 29 files of reports 1 and 2 give their `expect:` lines on W's `build/cerastes` (03:14 local; `vir.cpp` f4ce664c) in c23 and
c++20: 58 runs, 0 bad, 0 warnings. No existing file needed a split.** Finished 03:25 local; nothing of mine is running.

## New files [R]
| File (`tests/memory/...`) | Expect | Shape |
|---|---|---|
| `negative/static_local_ext_reject_sign_int.c` | `rejected` L14 | `static int` beside `unsigned *` |
| `negative/static_local_ext_reject_sign_char.c` | `rejected` L14 | `static char` beside `unsigned char *` |
| `negative/static_local_ext_reject_sign_long_reverse.c` | `rejected` L14 | `static unsigned long` beside `long *` (other direction, width 64) |
| `negative/static_local_ext_reject_sign_member.c` | `rejected` L20 | struct with `int` leaves beside `unsigned *` |
| `static_local_ext_sign_not_handed_out.c` / `negative/..._checked.c` | `verified` / `error check` L27 | twin of the four rejects |
| `static_local_ext_sign_char_signed.c` / `negative/..._checked.c` | `verified` / `error check` L24 | `char` beside `signed char *`: covered |
| `static_local_ext_sign_other_width.c` / `negative/..._checked.c` | `verified` / `error check` L24 | `int` beside `unsigned long *` stays accepted |

## Evidence [R]
- The 4 `reject_sign` files were written from the rule and are `verified` on frozen x4 (c23): `test-mutator-f/out/*.x4.out`.
- gcc, clang, g++, clang++ (`-Wall -Wextra -Werror`) on all positives of both reports: clean. `--check-headers`: 11412 of 11412.
- `lint_viper.py` (CERASTES_JOBS=1) on the 36 Viper files of the final runs: clean.
- Existing files: il-analyst-e report 2 (364 files, x4 against the new build) says no `verified` or `error` test is newly
  refused and no Viper differs; only the 4 new `reject_sign` files change. So `leaf_kinds` is as report 1 left it. I did not
  repeat that comparison.
- Not run: `run_tests.py` on tests, `lint_mutate`, the mutation check, `build_docs.sh`.

## Notes
- The message now reads "of type `unsigned int` that may be the local or a part of it": report 1's note 2 is fixed.
- Report 1's note 1 (the slow merged shape) still stands, not investigated.
