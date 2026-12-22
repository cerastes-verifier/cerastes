# test-mutator-b, report 3 (S16 session 1, lane B, phase 2 steps 2 and 3, Audit B should-fix 3), written 2026-12-22T20:15:14Z

## Outcome
- The 16 new tests pass on frozen/b1 as pre-registered, once each, both modes; no `expect:` line changed [R].
- The Silicon set is complete and clean: 255 of 255 items (204 program-mode pairs of the 106 changed programs, the 51
  changed self-test cases), base and b1 back to back per item; 0 verdicts off the `expect:` lines on either side,
  0 over the time rule, 0 needing the minima rerun [R: /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/s16/build/s16/s1/test-mutator-b/set/merged.txt, merge.py].
- Audit B's probe p13rok verifies on b1 with --timeout=900 in 261 s: not under 150 s, not unfinished either.

## New tests on b1 [R: /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/s16/build/s16/s1/test-mutator-b/after/summary.txt]
7 positives 10 of 10 harness items each (verify c23 and c++20, native-ok clang and GCC); 9 twins 2 of 2.
Wall per file, both modes, at load up to about 25: 21 to 39 s, except negative/..._receiver_vacuity 141 s,
loop_null_struct_param_two 75 s, negative/..._two_vacuity 81 s. The vacuity twin's c23 run back to back: base 14.1 s,
b1 15.2 s [R: after/vac_pair_*.log], so its 141 s was load.

## The set [R]
Sum of times: base 4355 s, b1 4508 s (x1.035). Highest against the limit (1.5 x base + 10 s):
- tests/memory/heap_loop_param_atoms.c c++20 118.8 -> 163.6 s (limit 188); c23 137.9 -> 153.8
- tests/long/.../owning_global_leaf_replace_member_false_alarm.c c23 104.6 -> 131.1; c++20 100.4 -> 112.6
- long tier otherwise: heap_loop_param_atoms_write_under_reads 87/95, 92/83; struct false alarm 162/148, 156/164 (all
  far under half their timeouts).
All pinned false alarms keep their exact lists on b1. F1: base reports permission at L35 as its old pin says, b1
verifies the moved file.
Run here (the box was M4.6's): first one worker, then from about 18:45Z two disjoint ones (edg.slot; lane-c.slot),
my own copy of time_rule.py (/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/s16/build/s16/s1/test-mutator-b/time_rule_b.py: W = lane-b, slot lock per item, rule 3's wait, stop at the first bad
item). The one pair cut off when the single worker was stopped was run again. Done 20:14Z.
Not run: the 10 new s16b_* cases (il-analyst-b ran them) and the 19 listed programs and 6 cases the build did not
change.

## Audit B, should-fix 3 [R: /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/s16/build/s16/s1/test-mutator-b/s3/summary.txt and *.log; c23, --timeout=900, one at a time under lane-b.slot]
Load 12 to 24 (other sessions and my two workers).

| variant of p13rok | base | b1 |
|---|---|---|
| v0 as written (o may be null, int array p in f, r = get(), invariant reads *r) | auditor: false alarm | verified 261 s |
| v2 no invariant/check on *r | - | verified 244 s |
| v1 no int array at all (19a off) | false alarm, exit 3, 20 s | verified 27 s |
| v4 v1 plus a counted int allocation in ANOTHER function (19a on, no array in f) | - | verified 31 s |
| v3 as v0 but o never null | verified 26 s | verified 24 s |
| v5 as v0 but no r at all (o may be null, the array) | verified 24 s | verified 20 s |

Which part costs: it needs both (a) 19d's conjunct with a root that may be null (v3, v5 fast) and (b) f's own int
array, i.e. its range place in the same loop (v1, v4 fast). It is not the invariant's read (v2) and not S11's cell
place by itself (v4). That Silicon spends the time branching on o == null against the quantified permissions is [I].
No program that verifies today gets slower by this: with o possibly null the base cannot verify it at all.

My recommendation: no test now; one listed line (m8 / record 0065 19d "As built"): an access through a pointer local
beside a pointer that may be null AND an array walked in the same loop verifies, but took about 4 minutes on a loaded
machine (near the 300 s default: the auditor's run at load 20 to 27 hit it). If you want it pinned, it can only be a
long-tier test with a `timeout:` line.

## Working tree of lane-b [R]
Mine: the F1 deletion, 16 new files, the one-line Pins comment in heap_loop_null_root_receiver_declared_after.c
(--check-headers green after it). The other modified files are other agents'.

## Not done
The mutation lane (after Commit 2). No process of mine is left; the z3/java now running belong to other drivers.
