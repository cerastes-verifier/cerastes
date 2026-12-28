# test-mutator-d, report 1 (2026-12-27, 18:43Z): points 1, 3, 4

## Outcome
**The final pass is green: 683 passed, 0 failed, 0 skipped** (224 files: every new and changed test and both doc examples, all modes, native-ok clang 134 / GCC 134), 831 s at `-j 3`, on `frozen/a1` [R test-mutator-d/logs/final.log]. **Nothing over 60 s** (slowest: `const_arr_ptr_pick_written.c` 40.9 s c++20, 38.6 s c23) [R logs/final.times].
Audited lint (`audit-al/lint`, c5l) on the pass's 341 `.vpr`: **341 clean** [R logs/lint-final.log]; run from a byte copy of its `scripts/` (test-mutator-d/lintc), because the audit tree has no `build/tools/viper-tokens.jar`.
`--check-headers` 15095 ok, 0 orphans. No must-fail verified.

## Done [R]
- Point 1, 12 new files: six `negative/const_arr_store_main_*.c`; `const_arr_lend_member_beside.c` with `negative/..._keep.c`; `const_arr_struct_copy.c` with `negative/..._{wrong,write,vacuity}.c`. The dropped-amount mutant still fails the changed lend positive (`internal`).
- Point 3: the 21 flips are in `tests/`; the 19 old files are removed with `rm` (unstaged). `array_rows_reject_const.c`'s six lines name L16, L21, L26 (the header grew by two; the program is unchanged).
- **19 files you had not listed:** `--check-headers` refused the 19 flipped positives for lack of an `error` twin (invariant 2), so I wrote 19 `_wrong` twins (18 in `memory/negative/`, `scalar/negative/sizeof_string_return_wrong.c`), one wrong claim each (`test-mutator-d/gen_flip_twins.py`).
- Point 4: `check.sh` floors 5815 / 1826; `test_run_tests.py` floor constants and fixtures to match (the case floor's "lowered" mutant is now 5814, was 140). `WiringCheckTests` 10 OK; `a1`'s self-test states exactly 5815 and 1826. `test_run_tests.py` whole: not run.

## Finding for you (fail closed, older than S15; no test for it)
A function that holds a `static const int` array and whose callee keeps a share of a pointer parameter's cell ends **exit 3**, `internal check: Silicon's own check of the postcondition` (beside the right `permission`). The same on `frozen/base`; without the array it is the `permission` alone, exit 1 [R test-mutator-d/probes/km_intT_val.c, km_intT_noval.c, keep_min.c]. So the lend twin keeps the share inside the loop instead.

Point 2 is next (2 runs, `round4.py`, 52 keys); report 2. Counsel calls: none.
