# test-mutator-8, report 2: point 3 started, running (no survivor has its reason yet)

**Outcome: the mutation run is going on the lane; 2 of 38 tests finished, no failed one, no "base differs".** Job `s19-jobs/tm8-mut` in `s19-lane`, started 17:12Z, 3 jobs (each Silicon run holds one of the lane's 4 slots, so another agent's lane_run gets one by day).
38 must-fail tests (S/tm8/mut/order.lst; forall_strlen_argument_or and its twin left out), C23, rows at the expected lines, every class, about 1400 mutants, Viper of b4. From the rate of the first two tests (83 mutants in 270 s) about 75 min in all, so about 18:30Z; rough.

    bash /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s2/tm8/mut/state.sh   # finished of 38, FAILED lines, DONE
    bash /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s2/tm8/mut/read.sh    # fetch; counts, owed.md (new unkilled groups)

First results (the two call_lend twins, 81 valid mutants, 64 groups): 1 killed, 80 survivors; 63 unkilled groups, **0 new** against the regeneration before Part B (s1/a2/vpr). Not a count yet: other tests may kill these shapes, and new ones may appear.
Stop: `touch STOP` in the job directory. A stopped or died run resumes with the command in the state file.
