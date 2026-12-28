# test-mutator-e, report 1: the tests of the merge

**Outcome.** All done and green on the joined build: 2177 passed, 0 failed, 0 skipped. Floors in `$W/scripts/check.sh` raised. No decision needed. Full check: not run.

## Test files [R] (under `join-wt/tests/`; all 8 are byte-identical in `$W/tests/`, `cmp` at 20:23)
- Four bound edits, literals: `memory/const_stat_struct_constexpr.cpp` and `_wrong` line 33 `int sizes[3]`; `memory/const_stat_struct_static_assert.cpp` and `_wrong` line 29 `int sizes[4]`. The two positives' line 4 `Pins:` no longer names an array bound. No `expect:` line changed, no line moved.
- New `memory/negative/const_stat_struct_reject_bound_constexpr.cpp`: `rejected cerastes-unsupported_expression` at L15 (namespace scope) and L21 (in a function); fail closed, question 1530.
- Landed `memory/const_stat_constant_front_end_made.cpp`, changed from the draft: 5 functions lost the unread `int n` and its `requires` (g++ and clang refuse it under `-Werror`, so `native-ok` failed); added `native-ok` and `mode:` lines.
- Landed `memory/negative/const_stat_reject_constant_dropped.cpp`: a `mode:` line added, so the draft's 13 `expect:` lines are each +1 (L30 to L182).
- Added beyond the briefing: `memory/negative/const_stat_constant_front_end_made_wrong.cpp` (`error postcondition @ L35`, the zero member). The runner requires an `error` twin; a `rejected` one does not count.

## Floors [R]
- `VIR_CASES_MIN=5615`, `VIR_REJECTIONS_MIN=1792`. 5615 equals the `.vpr` count of `orch/st-j`; 1792 is the orchestrator's figure, not re-counted.
- `test_check_parts.py`: 67 tests OK. `test_run_tests.py WiringCheckTests` (reads the real `check.sh`): 10 OK. Log `test-mutator-e/floors.log`, run under the build lock.

## Runs [R]
- `join-wt`'s binary reads vlibc at the compiled-in path `$W/third_party/vlibc`, which the real merge moved to `3d992b4`. The first run failed `const_stat_reject_constant_dropped.cpp` (`<string_view>` pulls `<string.h>`: errors in vlibc's `string.h`/`stdlib.h`). `test-mutator-e/run.sh` then bound the joined tree's pin `3e4d20f` over that path with `bwrap`, a private read-only mount seen by the run only.
- Step 3 (`test-mutator-e/all.log`): 656 `const_*` files of `memory/` and `memory/negative/` plus 133 test files the pin move added (138 less 5 headers): 789 paths, each in the modes its header lists; 2177 passed.
- The 8 files again with a copy of the merged binary (vlibc `3d992b4`, `merged.sh`): each outcome, line and tag as its header says (not through the runner).
- `run_tests.py --check-headers` on `join-wt`: 14775 of 14775 headers ok, 0 orphan goldens, 1 directory skipped.

Counsel calls: none. Processes: none of mine left. The binary copy is deleted.
