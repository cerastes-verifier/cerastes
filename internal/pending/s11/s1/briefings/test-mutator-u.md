# Part U: the unit-switch sweep, on the box (test-mutator-b)

Read the plan §3 "Part U" word by word (`$W/.claude/plans/s11-loop-places.md`), `$S/test-mutator-report-1.md` part B (the tool
`$S/tools/unit_switch.py` and its triage), record 0065 item 19 "Amended by S11", *The claim*.

**The claim tested:** giving a heap unit an unrelated counted allocation changes no outcome of a function with a loop, except
through record 0065 item 17's rows outside the loop's places and clauses (the per-type `free` rows, the `len == 1` user rows).

**Where:** the box (`ssh matt@clang4.cpp.al`), which is ours for now: no other session's full check runs (check `docker ps`
first; if one has started, stop and tell the orchestrator). The lane `~/cerastes-s11/base` is at Commit 1's object
`cb9497fd364256b88d1f8db74327203be64d3379`, built, container `s11-check` (idle; edg-backend-b's; it will run the full check
later: **do not change that checkout or its build**). Make a second checkout beside it, `~/cerastes-s11/unit-switch` (a copy of
the lane, never committed), and your own container `s11-unit` (`docker run --init`, the same image and mount recipe as
`$S/tools/box_remote.sh`). Jobs: up to 60 until 05:00Z, 24 after; look at `uptime` and `free -g` first and lower it if the
load is over 100. Nobody else's containers or trees are touched.

**Do:**
1. The base regeneration that selects the programs is `$S/base/vpr` (681 expected): send the manifest, not the Viper.
2. Apply the tool in the second checkout, in place; the list of programs it refuses (language, headers, options) is kept.
   `// timeout:` lines stay as they are. The `native-ok` lines stay (settled).
3. That checkout's `run_tests.py` over the changed files, `--long` for the 11 long ones, on Commit 1's binaries.
4. **The triage** of each difference from its `expect:` lines, as the plan says: a must-fail program that VERIFIES is a **stop**
   (message at once), unless its "Pins:" text says it is a false alarm on a correct program (then listed); a positive that fails,
   or an error that moves: first check that the program without the appended function gives its `expect:` outcome there too, then
   reduce it, name the row, and put it in one class: in a loop's places or clauses (the owners' included) = a finding for Part A;
   item 17's rows outside a loop = listed. At most 2 hours in all; what is not triaged is listed as such.
5. The table goes to `$W/internal/pending/s11/unit-switch.md` (this one file under `internal/` is yours): counts (selected,
   refused, run, unchanged, differing), one line per difference with its class and the row, the exact commands.
6. Clean up: stop and remove `s11-unit`, delete `~/cerastes-s11/unit-switch`, zombies before and after, disk before and after.
Report `$S/test-mutator-b-report-3.md`. If the full check must start while you still run, the orchestrator tells you to pause:
stop your runs (whole process groups) and keep the results so far.
