# edg-backend-2, lane F stage 1 (report 2, 2026-12-30 about 02:25Z)

## Verdict
Partial (the S19 cost set is still running on the lane): **no flag removes a false alarm**, and none has removed a time-out in a useful way.
`--moreJoins=2` is harmful (verified correct programs become exit 3, many right reports become "internal check"); `--exhaleMode=2` changes no exit
status in the 108 finished program/mode rows and adds one wrong `invalid-free` row in `heap_loop_replace` and `heap_loop_swap`. No program that is
reported today verifies under either flag. On what is finished, stage 2 is not earned.

## Measured
- Table: S/lane-f/stage1.md (116 rows so far; three settings; 16 cells missing, all of the cost set).
- 43 `*_false_alarm*` tests (the 2 c23-only in c23), limit 300 s: same exit under `--exhaleMode=2`; `--moreJoins=2` turns 8 of them (both modes) from
  exit 1 into exit 3.
- C1 (my own programs: `sum` of N aliasing `reads` behind a `wrap`; record 0037's shape is not in the tree): N=4 verifies today in 123 s (139 s with
  eh2; exit 3 in 17 s with mj2); N=5, N=6, N=6 with a wrong `ensures`, and N=4 beside a loop: no verdict in 300 s today and with eh2, exit 3 with mj2.
- C2 (my own programs, two written `owns_block` sites through loads: struct members and `int **`, quiet and with a drop): all verify today, 11 to 64 s;
  eh2 within noise; mj2 makes the `int **` pair exit 3. A wrong twin is reported in all three.
- C4: `four_outputs_no_verdict.c` 300 s today and eh2, exit 3 with mj2; `i01_owning_both_correct.c` 300 s, and with mj2 in c++20 exit 1 (false).
- F6 (`loop_written_moved_owns_false_alarm.c`): exit 1 today and eh2, exit 3 with mj2.

## The binary and the proof
- Patch: S/lane-f/measure.patch (`CERASTES_MEASURE_SILICON`, replaces an option of the same name), only in the detached worktree S/f-wt; never committed.
  Frozen: S/frozen/measure; lane: /work/cerastes/frozen/measure/cerastes (lane source restored with git checkout, its build/cerastes relinked from base).
- Proof (S/lane-f/proof.sh, the java command line read from /proc): a plain file gets the two options appended; a file with a predicate gets
  `--exhaleMode=1` in place of the driver's `--exhaleMode=2`.

## Machine and honesty notes
- All verifier runs on clang4 in cerastes-m4.8; none on this workstation. Host load 30 to 110: times are not comparable to a second.
- Up to 15 of our runs at once for about 20 minutes (night hours); the 40 GB container hit its limit (memory.events `max` 1333), `oom_kill` 0, so no run
  was lost. The cost set runs 3 at once, one per setting: its programs run one at a time within a setting.
- My first C1 programs were wrong (an `ensures` read through an atom stated after it); rerun as set `c1`, the old rows are left out of the table.

## Running, and to finish
Lane, detached: `bash /work/cerastes/runs/lane-f/stage1_run.sh cost` (21 S19 cost programs, c23 and c++20, three settings; started 01:58Z, estimate done
by 04:00Z). Done when `runs/lane-f/cost.log` says STAGE1-cost-DONE. Then:

    L=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8/build/m4.8/s1/lane-f
    rm -rf $L/out; ssh matt@clang4.cpp.al 'cd ~/cerastes-lanes/m4.8/runs/lane-f && tar -c --exclude="*.vpr" --exclude="*.map" out log.* *.log' | tar -C $L -x && python3 $L/collect.py $L

and correct $L/conclusion.md (collect.py puts it at the head of stage1.md). Early mj2 rows of the cost set: `call_struct2_cell_{R,Wa}.c` exit 3,
`c12t.c` 300 s, `call_struct3_keep_R.c` verified.

Counsel calls: none. Lane F stage 2: not started. Part N: not started.
