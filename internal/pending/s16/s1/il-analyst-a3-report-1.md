# il-analyst-a3, report 1 (S16 s1, lane A): Audit A's finding 1 is fixed; the older hole exists on the base and the same fix closes it

A = /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/s16/build/s16/s1/lane-a, D = /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/s16/build/s16/s1/il-analyst-a3.  [R] = read in code or output of this session.

## The older hole: YES (D/older-hole.md, D/p/, D/out/) [R]
A contract WITHOUT a body whose ensures has a value fact of `*r` after `owns(*r)` (or `reads(*r)`), where a cell (owning int *p)
covers beside structure leaves of the type: **verified wrong on frozen/base (committed code, 119d3d93) and on a1, c23 and c++20**
(h3, h7: two one-leaf structures, q3: reads). Its twin fact `*q == 5` is a false alarm (h4). Bodies are fail closed on the base
(direct return rows + Silicon's check of the routed ensures): correct ones exit 3 (h2, h6, q1: a null structure beside the cell).

## Fix (A/src/vir/lower.cpp, three places) [R]
- cov_of: the out parameter `bool* leaf` is now `E* by_leaf`: the disjunction of the structure atoms' leaf terms, each with its
  atom's guard (same E nodes, same order, so a leaf-only cover keeps its text byte for byte).
- The routed read (item 7, ~15520): `ite(by_leaf, routed, read)`, not `ite(cov_of(...), routed, read)`.
- The other reader (~13255) tests `by_leaf && facts`, as before `leaf_cover && facts`.  M4.7's Merge M: by_leaf is collected
  beside `terms` in the same loop, so may_cover applies to it.
selftest_cases77.inc: 7 cases `s16a_route_*` (nobody free/leak, nobody value/value_other, body held/unheld, leaves_only) with
text checks (the routing condition is the leaf equalities; no line has the old whole-cover routing).

## Proofs [R]
- Build clean under the lock; format.sh --check: 142 files conform. Frozen /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/s16/build/s16/s1/frozen/a2 (SHA256SUMS OK).
- Self-test 4857 lowering cases, 1418 rejections, 0 problems.  Against a2-agent's (first build) st: only the 14 new files; against
  base/st: the three va-selftest cases and new files.  Silicon (run_tests.py on the 7 new .vpr): 7 passed.
- Regeneration D/vpr: 12910 of 12910.  vprdiff against the first build (il-analyst-a2/vpr): 12882 in both, 12882 identical,
  0 differences (28 only new: newer tests).  Against base: 10 differences = the five programs of va-list.txt in both modes;
  classify_va.py with va-kinds.txt: 5 changed, 5 listed, 0 outside, 0 failing, 182 lines all carried (as the first build).
- Lane A's 40 new tests (80 files), a1 against a2 Viper (D/vpr-a1new): 22 .vpr differ, maps none; every changed line (22 ensures,
  4 assert) is a deletion only, of the cell's term from the routing condition. Files: cover_read_* (6, both modes),
  owning_cover_body_route(_unheld), owning_param_nobody_route(_leak, _member_free).
- Audit A's 61 programs on a2 (c23; z1 z2 r1 r2 r3 also c++20), against its a1 logs: 56 identical, 5 differ, all intended:
  z1 verified -> lifetime L20, invalid-free L21 (x2), leak L26 (must fail); z2 false invalid-free+leak -> verified;
  r1, r3 exit 3 -> verified; r2 loses the false invalid-free at L38 and the leak at L40 (keeps drop's leak L32 and the true
  double free L39).  m1-m7, l1, t1-t4: identical.  c1-c3 exit 3 as before (note 4).
- T-A's 12 probes (p1 p2 p2b p4 p5 b1 b1o b2 b3 st1 st2 d4): same messages as the first build.
- Probes h1-h7, q1-q3 on a2: all the correct outcome (h1/h5 postcondition; h2/h4/h6 verified; h3/h7/q3 check; q1/q2 verified).
- No contract that was well-formed became ill-formed in anything run.

## Not done / not mine
- Lane A tests were not run as tests (test-mutator-a2's; it has cover_read_* for the older hole).
- internal/encoding.md ~853 ("routed through the covering leaf when two or more leaves exist") should add "under the leaf terms'
  condition only" (not my file).  Lint not run.

## For the orchestrator
The record's "*The read of a covered place*" says of z1 "no commit had it"; the value-fact form IS in committed code (base) and so
on main until this lands.  Record/handoff should say so.  No decision blocks me.
