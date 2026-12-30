# il-analyst-C, briefing 1 (Step 0: table T-A; then Part A)

Read `$S/briefings/common.md` first, then `survey-calls.md` and `internal/pending/m4.7/s8/il-analyst-2-report-1.md` sections 3 and 4.
Role `il-analyst-C`. You are the holder of `src/vir/lower.cpp` in the main worktree for this row (S19's column of §2's
table only) and of `src/viper/selftest_cases119.inc`. **No edit of `src/` before the orchestrator says that record 0086 is filed.**

**Now: table T-A** (45 minutes), by hand-edited Viper of the base's own output. It decides the rule text, so it must be able to say no.
Emit with `$S/frozen/base/cerastes` through the hook `--cerastes_verify_selftest=silicon_timeout` or `--keep-vpr`, edit, and run Silicon with the driver's
arguments; on the lane once `$S/lane.md` exists, before that at most 2 small runs here through `$S/tools/memrun`. Rows:
1. **Named amount (C5):** the three ten-call programs of that report (by reference, `heap10`, `combined`): the lent liveness amount assigned
   once to a `Perm` local directly before the call, the rows and the call naming it. Times before and after.
2. **Bound minima (C10):** a structure of 4, 6 and 8 `int` members lent whole by `cerastes_reads(*p)`: each minimum of the chain (lower.cpp 24106, 24180 to
   24220) in its own local. Text size and time.
3. **Capped by the caller's own share (E19):** `m4e.c`, `m4f.c`, `m9.c` in `internal/pending/ma/a2/planning/spikes/models/`: `min(perm(..), amt_j)`.
4. **Capped by what the call returned (E20, E3, F14):** `internal/pending/m4.7/s8/audit-b/p/ie11_two_gets_no_static.c`,
   `internal/pending/m4.7/s2/probes/two_made_two_destroyed_exit3.c`, `consumed_beside_global.c` there: `min(perm(..), <the output temporary of the call that gave the pointer>)`.
5. **The sum terms between two different globals (C3)** dropped (24516 to 24528): eight escaped `static` locals and a function without a body (write the program).
For each of 3 and 4 **a wrong twin that must still fail** with the cap in place, and in the right category: a callee that keeps more than it was lent
(its `ensures` returns less, the caller then writes); one result freed twice; a caller that gives away what it only borrowed. For 1, 2 and 5 a
wrong twin each as well (the caller lacks the permission). Then `tests/memory/result_live_given_same.c`, `m4g.c` and `m4d.c` must still verify under the caps.
**A wrong twin that verifies stops this part: report it at once.** Every table row: the program, the edit, the outcome with the
failing row and category, seconds, and whether the machine killed it.
Also answer from the code: (a) which existing shapes the caps would touch besides the entries' own, and whether a cap can turn a right program into a
failure (a caller that holds more than `amt_j` of the place: an atom beside a group, two atoms over one block, a fold in between, a pointer
reassigned after the call that gave it); (b) what a call inside a loop does with the output temporary.
Report `$S/il-analyst-C-report-1.md`; the programs and `.vpr` files under `$S/t-a/`.
