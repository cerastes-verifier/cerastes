# test-mutator-3 report 4 (S18 session 1: the Re-read H2-R2 tests on h2e), 2026-12-27

W = `.claude/worktrees/s18`, S = `W/build/s18/s1`. [R] = output of this session. Counsel calls: none.

## Outcome
- **All memory drafts are exact on h2e: no expect line to correct.** [R] A copy of `frozen/h2e`
  (`test-mutator-2/bin/h2e/`, sha256 first 16: bee9ac3d75762513), one run at a time (`test-mutator-2/out/h2e/`):
  39 rejected files, 62 runs (no-prover hook), 0 differ; 34 verified and `error` files, 58 runs (Silicon), 0 differ.
- **9 new files copied into `tests/memory`.** [R] All 127 files of `test-mutator-2/landing-commit2.txt` are byte for
  byte their drafts; `--check-headers tests/memory tests/annotations` 10522 of 10522 ok, 0 orphans; `git status`:
  125 new and 2 changed files under `tests/memory`, no `expect:` line in the diff of the changed ones.

## New tests (`gen2.py`); each rejected one verified on the base, its `b` half too
| `negative/own_text_structure_*` | expect (the definition) | modes | linked, plain / ASan |
|---|---|---|---|
| `pointer_variable.cpp` (gi_ptr) | L8 | c++20 | exit 3 / 3 |
| `pointer_member.c` (mb_own) | L8 | both | exit 3 / 3 |
| `function_typedef.c` (td_own) | L8 | both | exit 3 / 3 |
- Must-verify `own_text_structure_function_types.c`: the three shapes (typedef, member, variable) over a structure that
  the header defines, both modes, native-ok, with its `error` twin `negative/..._wrong.c` (check). [R] base and h2e;
  `-Wall -Wextra -Werror` clean (gcc, clang, g++, clang++). The variable is `extern` in the header and defined in the
  `.c` file, so that one file serves both languages (the `inline` variable of gi_ptr is C++ only).
- `structure_noreturn_member`'s "no wrong program" note stands.
- [R] The `b` halves on h2e: 46 runs refused with one error, 3 accepted (the three function `noreturn` tests' `b`
  files, as on h2d).

## Not run
`run_tests.py` on `tests/memory` (it rewrites `build/vpr`): the harness's own native-ok of the memory positives has
not run. `check.sh`, `run_contracts.py`.
