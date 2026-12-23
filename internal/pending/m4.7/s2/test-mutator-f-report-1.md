# test-mutator-f report 1: the tests of the enumeration sentence (M4.7 session 2)

**Outcome: done. 19 files under `tests/memory/` (17 new, the `leaf_kinds` pair edited), 38 single runs on W's `build/cerastes`
(02:59 local, il-analyst-e's) in c23 and c++20: 38 as expected, 0 warnings. All 7 `rejected` files are `verified` on
frozen x3 (c23), so each pins the new sentence.** No `src/` file, no other agent's test touched; nothing of mine is running.
Ran 02:50 to 03:09 local.

## Files [R]
`tests/memory/negative/static_local_ext_reject_enum_*.c`, each `rejected cerastes-unsupported_declaration` at the local:

| File | Line | Shape | Twin (`tests/memory/static_local_ext_enum_not_handed_out*`) |
|---|---|---|---|
| `_direct` | 20 | `enum color : int` beside `int *` | base |
| `_loaded` | 20 | beside `int **` with `owns(**r)` | base |
| `_member` | 26 | struct `{enum color c; int k;}` beside `int *` | base |
| `_plain` | 20 | plain `enum` beside `unsigned *` | `_plain` |
| `_output` | 20 | reverse direction: `static int n` beside `enum color *` | `_pointer` |
| `_pointer` | 20 | pointer depth: `static enum color *p` beside `int **` with `owns(*r)` | `_pointer` |
| `_other_enum` | 20 | two enumerations: `enum color` beside `enum shade *` (the record's "and through it ...") | `_plain` |

- Must-verify (nobody hands out; `native-ok`): `static_local_ext_enum_not_handed_out.c`, `_pointer.c`, `_plain.c`, each with a
  `negative/..._checked.c` error twin (`check` at L31, L26, L22; check-headers requires an `error` twin).
- `static_local_ext_enum_other_width.c` + `_checked` (L29): a handed-out `enum : short` beside `int *` is still accepted (the
  same-width condition; an over-refusal fails it).
- `leaf_kinds` split: `static_local_ext_leaf_kinds.c` now `bool`/typedef `int`/pointer leaves, no enum; `_checked` has 3 rows
  (L44, L54, L64; was 4). New `static_local_ext_leaf_kinds_enum.c` + `_checked` (L38): enum leaf, `enum color *` output only,
  no `int` output. This changes `expect:` lines of this session's uncommitted `leaf_kinds_checked`, as my briefing item 2 asks.

## Checks [R]
- gcc, clang (`-std=c23`), g++, clang++ (`-std=c++20`), `-Wall -Wextra -Werror`, on all `enum*` and `leaf_kinds*` positives: clean.
- `run_tests.py --check-headers`: 11400 of 11400 ok.
- `lint_viper.py` (CERASTES_JOBS=1) on the 24 Viper files of the final runs: 24 files clean.
- Not run: `run_tests.py` on tests (none given), `lint_mutate`, the mutation check, `build_docs.sh`.

## Notes for you
1. **A slow shape, not investigated.** My first single positive (one function with 5 `static` locals, 4 declared-only functions,
   one of them `owns(*r) && owns(**r)`) hit my 240 s timeout in c23 (load average 6 to 7; c++20 was still running at 108 s when
   I stopped it). Split into three files it takes seconds. The shape is many atoms on a method without a body beside a loaded
   output [I]; the file was overwritten by the split. I killed that run's process groups (mine only) and checked they were gone.
2. The new message reads "gives `owns` of a `int` that may be a part of it" (`a int`; and for an enum match the object may be
   the whole local, not a part). Wording only; `src/` is not mine.
3. Evidence for the discrimination: `test-mutator-f/out/*.x3.out`; final runs: `test-mutator-f/final.txt`, `test-mutator-f/out/`.
