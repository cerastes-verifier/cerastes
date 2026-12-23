# test-mutator-e report 2 (747 after the `owning` correction), 2026-12-23T05:32Z

## Outcome
[R] `helpers11.diff` is applied to $W/tests (13 lines in 11 files; no `expect:` or comment line). The 747 set and the 11 pass on edg-backend-e's corrected builds.

## Changes
- `negative/call_no_contract_owning_result.c` removed (untracked, my own file).
- New: `call_contract_owning_result.c`; `negative/call_contract_owning_result_leak.c` (`leak @ L17`, the `owns_block` half); `negative/call_contract_owning_result_no_test.c` (`null-dereference @ L13`, the `r == NULL` half).
- `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s4/test-mutator-e/helpers11.diff` replaces helpers13.diff (deleted). `struct_array_owner_result.c` and `reject_owning_field_bodiless_result.c` are unchanged.

## The 747 commit's files (all under tests/memory)
- New, 19: `call_contract_struct_{ptr,value,result,ptr_ptr,not_invalidating}.c`; `call_contract_owning_result.c`; `negative/call_contract_struct_{ptr_forgets,value_forgets,result_silent,ptr_ptr_forgets,not_invalidating_forgets}.c`; `negative/call_contract_owning_result_{leak,no_test}.c`; `negative/call_no_contract_{struct_ptr,struct_value,struct_result,struct_ptr_ptr,not_invalidating}.c`; `negative/call_no_contract_operator.cpp`.
- Changed, 11: the files of `helpers11.diff`.
- Not in it (Part C): the three `fnptr_call_*contract*` files.

## Evidence [R]
- Corrected `cerastes.b747` (same hash as `b2-wt/build/cerastes`): 63/63 runs as expected (747 set, the 11, and the two unchanged files), each test in its declared modes.
- `$W/build/cerastes` as rebuilt at 00:24 local: 69/69 (the same plus the three Part C files).
- `frozen/base1` (no fix): the three owning tests give the same verdicts (6/6); the operator test reports `verified`.
- `clang-21` and `gcc-16`, -Wall -Wextra -Werror, both standards: the owning positive is clean.
- `run_tests.py --check-headers`: all ok.
- Not run: `run_tests.py` on tests, the lints, any build of `main` alone.

## One point against edg-backend-e's report
It calls `CERASTES_OWNING int *make(void);` a widening ("was call_without_contract before"). [R] On `base1`, without the fix, a call of it was accepted and reported `verified` (the run loop made the function early). Only the first version of the fix refused it. So against `main` nothing widens for this shape as I ran it (a caller that frees the result). Do not copy the sentence into the record or the commit message without this check.

Processes: none of mine left.
