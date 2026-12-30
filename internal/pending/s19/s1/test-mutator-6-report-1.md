# test-mutator-6, report 1 (S19 session 1)

**Outcome: the mutation run is started on the lane and NOT finished, so no survivor has its reason yet and no count stands. Point 2's hand edits of the caps are done: each kind of cap has a positive test that fails without it. Nothing changed in `tests/`, `scripts/`, `src/`; nothing committed; no counsel call.**

## The run
- `scripts/viper_mutate.py`, every class, on the rows at each test's expected lines, over 26 tests (22 untracked in `tests/memory/negative` + the 4 drafts of `S/tests-a6`), Viper regenerated with the lane's `a2` (its `src/` equals the tree's; 52 files, 0 missing). 782 mutants. Started about 09:38Z in `s19-lane`, detached.
- Forecast: rough, 60 to 100 min from the start (ends about 10:40 to 11:20Z). `call_lend_struct_eight_missing` takes about 30 s a run.
- At 09:54Z: 6 of 26 tests done, no failed one. Partial: all 9 Part A mutants of those 6 survive (bound rows 6, sum 2, liveness 1). For two of the twins (`call_lend_local_range_cell_borrowed.c`, `_kept.c`) I ran the unmutated Viper: the expected error there is a `perm(..) == write` row, not a row of the lending call, so no mutant of a call row can lose it. Point 2 needs a killing test from another twin or a reason.
- While it runs it uses all 4 job slots of the lane (the same flock files as `lane_run.sh`, one per Silicon run). Another agent's `lane_run` gets slots only now and then; I added a 0.5 to 1.5 s pause before each of my runs for that (in the tests started after 09:47Z).

Commands (S = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s1`):

    $S/tm6/wait.sh     # at most 3.5 min; prints DONE, or how many of 26 tests are done and any failed one
    $S/tm6/read.sh     # fetch and analyse: counts for Part A rows and for the others; $S/tm6/res/unkilled.txt, killers.txt

- A row counts as Part A's when it is an `assert` that reads a named amount (`amt__N`, or a range amount `t__N`); the others are counted only (point 3). Groups are (row kind, class, row shape) over all 26 tests, so a shape one test kills is not listed.
- Left to do after it: a reason or a killing test for each line of `unkilled.txt` (point 2), then the counts (point 3).

## The caps (point 2), hand edits on the positive tests' own Viper, this workstation, `memrun`
Each cap step `X := (Y < cap) ? Y : cap` of one kind replaced by `X := Y` in the whole file (`$S/tm6/caps.py`; files and logs in `$S/tm6/caps/`). C23.

| kind of cap | positive test that then fails | what fails |
|---|---|---|
| cell, parameter | `call_lend_local_range_cell.c` (and `_literal.c`) | precondition of `range_then_cell`: insufficient `lvloc(block_of(p))` |
| cell, parameter | `call_keeps_owned_result_lent.c` (draft), `const_stat_struct_lend_live_keeper.c` (draft) | a later liveness row |
| range, parameter | `call_lend_range_local.c`, `call_lend_range_empty.c` | precondition of the callee: insufficient liveness of the local range |
| output temporary | `call_two_given_results.c`, `_literal.c`, `call_lend_two_paths.c` | precondition of `give`/`put`: insufficient liveness; `amt__1 < write` |

- These four still **verify** with their cell caps removed: `call_lend_param_atoms.c`, `call_lend_struct_eight.c`, `call_lend_unsequenced.c`, `call_ten_pushes_param.c`. So they do not pin the cap; the tests above do.
- The caps are assignments, not rows: `viper_mutate.py` makes no mutant of them.

## For the caller
- A first stage mutated every amount row of every file, also at lines that pass. I dropped it: a row of a passing call cannot be killed by that test, so all its survivors say nothing. Its `out/parta`, `out/other` on the lane are to be ignored (some files there are empty on purpose, to skip tests; no process was killed).
- The call's own precondition maps to `internal` in the `.vpr.map`, and the rows before it carry `permission`.
