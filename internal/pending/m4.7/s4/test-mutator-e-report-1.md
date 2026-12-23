# test-mutator-e report 1 (question 747 tests), 2026-12-23T05:21Z

## Outcome
[R] Step 1 (b) is in the tree (19 new files); step 1 (a) is a patch, NOT applied: `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s4/test-mutator-e/helpers13.diff`. All pass in both modes on the fixed builds.

## Files for the 747 commit (16 new, all under $W/tests/memory)
- Positives: `call_contract_struct_{ptr,value,result,ptr_ptr,not_invalidating}.c`
- Error twins: `negative/call_contract_struct_{ptr_forgets,value_forgets,result_silent,ptr_ptr_forgets,not_invalidating_forgets}.c`
- Rejections: `negative/call_no_contract_{struct_ptr,struct_value,struct_result,struct_ptr_ptr,not_invalidating,owning_result}.c`
- `owning_result` is one more than the briefing's list: `CERASTES_OWNING int *make(void);`, the marker route, no structure. Only an `owning` PARAMETER is a contract (0040 item 3). Its `twin:` is `struct_array_owner_result.c` (one of the 13).

## Apart: a later commit (Part C), must NOT go into 747's
`tests/memory/fnptr_call_contract_callback_member.c`, `negative/fnptr_call_contract_callback_member_forgets.c`, `negative/fnptr_call_no_contract_callback_member.c`.

## helpers13.diff (13 files)
[R] `CERASTES_ENSURES(true)` added on the same line to each bodiless declaration; no line count or comment line changes. `git apply --check` passes on $W; the 13 files do not differ from `main`, so it applies there too.
[R] No helper returns a structure (the two owning results return a pointer to one); no test needed a fact.
[R] Viper of the 12 encoded tests against `base1/vpr`: additions only (`ensures true` and the helper's contract well-formedness method). `reject_owning_field_bodiless_result.c` has no base Viper (rejected).

## Evidence [R]
- `runset.py` (memrun, -P 2), binary = edg-backend-e's `cerastes.b747` (merge M + fix): 58/58 (16 files + the 13 patched copies, two modes).
- The same with edg-backend-e's `cerastes.W` (W + fix): 38/38 (all 19 new files, two modes).
- Without the fix (`frozen/base1`, c23 full run): all 6 `call_no_contract_*` programs report `verified`. The callback one reports `verified` on W before the fix. So each rejection test fails if the contract test is skipped again.
- `clang-21` and `gcc-16`, -Wall -Wextra -Werror, C23 and C++20: no diagnostic on the new positives and the patched positives.
- `run_tests.py --check-headers`: 12062 of 12062 ok (the first try hit another agent's file vanishing mid-read; the retry was clean).
- Not run: `run_tests.py` on tests, the lints, the self-test, any build of `main` alone.

## For the orchestrator
1. Proposed, outside the named files (`*.c` only): `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s4/test-mutator-e/proposed/call_no_contract_operator.cpp`. `pt c = a + b;` with a bodiless, contract-less `operator+`: `verified` on base1, `call_without_contract @ L22` with the fix. It is a second encoder route (C++ operator call). I would add it to the 747 commit; say so and I or you copy it to `tests/memory/negative/` (it is not run through the harness yet).
2. [R] Also accepted before and refused now, no test: a struct-taking declaration with only `CERASTES_DECREASES(0)`; a discarded structure result. Same test in the code as the listed cases, so I would leave them.
3. [R] One twin had two reasons at first (`null-dereference` and `permission`); its contract now says `*slot != NULL`, so only `permission` fails.

Processes: none of mine left. Scratch: `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s4/test-mutator-e/` (`gen.py` generates the 19 files; re-running it writes only to `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s4/test-mutator-e/t/`).
