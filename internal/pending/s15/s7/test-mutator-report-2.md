# test-mutator 2 (S15 s7): Part W's tests on w4, audit and lint-audit additions, mutation lane
Paths below: W = the s15 worktree, S = W/build/s15/s7, T = S/test-mutator, M = T/mut-w. No wrong program verified. No existing expect line changed. Nothing staged or committed. counsel: no call.

## Step 1-3 on S/frozen/w4
- Part W's tests (26 under tests/memory) and the doc example: each once, 19 to 78 s, every outcome as written. A single-file run of a positive also printed "const_mem_loop_owns_block.c has no twin" (next point); nothing else failed.
- FOUND: `const_mem_loop_owns_block.c` (committed) had lost its only twin, the deleted negative/const_mem_loop_owns_param.c. Added negative/const_mem_loop_owns_block_keep.c.
- `run_tests.py --check-headers`: 16631 ok, 0 orphans (after all additions). Harness not changed.
- run_contracts levels 1 and 2 (T/sweep.lst, plus the new right tests with a main): 0 stopped or different. At level 2, 4 of the first 9 programs are "refused" by GCC's opt-in (a value parameter used in a postcondition must be const).

## New tests (16 files under tests/memory, all passed on w4 in every mode of the file)
Right: const_mem_loop_owns_array_only.c, _array_only_inner.c, _array_only_null.c, _guard.c, _array_made.c
Must-fail (negative/): _array_only_store, _array_only_inner_dead, _array_only_null_dead, _block_keep, _array_made_store, _array_made_keep, _const_object (audit WL2 F3), and four for rows nothing killed: _guard_reads, _guard_reads_array, _array_reads, _array_move
- Audit W repair 1: the checks behind `return` in array_only.c were my own edit; moved above, of_plain has them too. No other new test has a check behind a `return` or in a branch never taken.
- array_made.c also has `scalar` (a `const int` member of a made object): without it no right test held the scalar leaf's kept-value row.

## Mutation lane (done, nothing running)
Command: `MEM_ONE=16G S/tools/memrun bash M/lane2.sh 2 2` (resumes; 25 must-fail tests in M/order.lst; results M/out/*.jsonl). Count: `python3 -I M/survivors.py` -> M/unkilled.txt.
25 tests, 920 mutants, 163 killed, 757 survivors, 0 invalid, 172 unkilled (class, shape) groups. NOT sorted group by group into (a)/(b)/(d); the sorting below is of Part W's own rows only.
The lane mutates only rows on an expected line and cannot show what holds the atom's rows, so: M/hand.py (every row of one kind dropped at once, in 25 must-fail and 17 right tests; 521 runs, M/hand.log, hand.jsonl, hand-new.jsonl; `python3 M/hand.py -j 6 <tests>`, env T/t2/env-w4.sh) and M/value.py (the value rows).
The hand runs ran before `scalar` was added to array_made.c (value.py was run again after it).

## Record 0078 line 154, row by row (which test fails when the row is dropped)
| row | held by |
|---|---|
| entry: at least the const share, scalar leaf | param_reads |
| entry: the same, array | array_reads |
| back edge: at least the const share, scalar | guard_reads, null_reads |
| back edge: the same, array | guard_reads_array |
| back edge: asks the entry amount, scalar | move, array_only_inner_dead |
| back edge: array marked row | array_move |
| invariant `acc` with the amount (and the exit gives back) | +array_made, +array_only_inner, array_made_store/keep, array_only_inner_dead |
| invariant array marked row | +array_made, +array_only, array_move, array_made_store/keep, array_only_store |
| invariant `amount > none` | +heap, +null, vacuity |
| value kept (scalar and array) | +array_made (value.py: check at L39 and L55) |

## Nothing kills (by reading, not by a run, why)
1. Entry array marked row. (b): the array place's own row. A callee that keeps slot 1 before the loop is refused with the clause's line in c++20 and at the `while` line in c23 ("this loop begins without the permission to every element"); probe not kept (one program, two lines).
2. `amount > none` rows of the entry and the back edge. (a): for a `const` leaf implied by the `>= const share` rows at the entry, and held again by the invariant's row.
3. The invariant "a local half is held while kept" (`c == &a.id ==> kv >= write / 2`). (a): at the back edge the atom's explicit `perm >= write / 2` asks the same of what c names; no right test needs its knowledge.
4. Back-edge array amount >= share on the local/heap tests other than guard_reads_array: killed there only, as the table says.

## Scratch
T/t2/ (env-w4.sh, one.sh, per-test logs and .vpr in r/), M/{lane2.sh,survivors.py,classify.py,hand.py,value.py}.
Once a lane run was cut by my `timeout` and left its viper_mutate running; stopped with stopours.sh before its result was used; inner_dead's out file then had its 52 lines.
