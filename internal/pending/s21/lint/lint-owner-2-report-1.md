# lint-owner-2, report 1 (S21 session 1)

OUTCOME
- The lint of Commit 1L is whole for E21 alone, with your change (the loop's liveness row a permission row).  The text is
  final unless the one run still open (S/c1/vpr whole, below) finds something.
- The lint did NOT see a kept `live` atom: it refused the lowering's rows ("calls no function whose contract may keep a
  share").  Fixed.
- The fixture re-emitted from frozen/c2 differs from the BASE's emission by added rows only, but from the file in the tree
  by more (old drift).  The 3 red tests are green; no committed assertion changed.
- The two two-literal tests: 4 of 4 runs as expected on the lane with frozen/c2.
- Three expectations of the predecessor's uncommitted `test_what_a_contract_keeps` changed (below).

## The lint, what changed (all in the `contract_keeps` / loop-row region, the two row-kind functions and ro_body)
1. `contract_keeps` reads the liveness `lvloc(..).lv` at a ghost amount (a `live` atom).  An `owns` atom has the same
   liveness term beside its cells at `write` and is no keep, and the text does not say which atom it is: a lone liveness
   share is "surely" only where no `requires` cell is at `write`, else "may".
2. A pair under a condition is now "surely" (`_acc_guarded`, by the parenthesis level).  The lowering writes the rows for
   such a pair (probed: live, reads, reads_range, `||` and `?:` forms), so the predecessor's gap 3 was no gap.
3. Loop liveness row `assert acc(lvloc(B).lv, share)` (kind "A", map `insufficient.permission`); at a `return` and a call
   the comparison stays; each form is refused at the other's place.

Changed expectations of the predecessor's tests (new in this session, not in HEAD): "a guarded pair, a conditional" and
"a guarded pair, an implication" (False, True) -> (True, True); "a liveness atom alone" keeps nothing (False, False) ->
"a liveness atom kept" (True, True).  `HELD_LOOP_VPR`: its 12 loop liveness rows restated as permission rows.

## Tests and mutants
- `HeldGroupLoopRowTests` 17 ok; new: the rows after a kept liveness share (plain, under a condition: clean, and refused
  when dropped), no row due after an `owns` that does not come back, each form refused at the other's place.
- `GroupLoopRowClassTests` 4 ok; new classes `gl-live-compared`, `gl-live-elsewhere`; the run-dropped mutants also on the
  liveness and conditional variants.  The new readings' tests fail on the predecessor's lint (10 subtests, mirrored copy).
- `python3 -m unittest discover -s W/scripts -p test_lint_viper.py -k Literal -k ReadOnly -k Held -k Snapshot -k GroupLoop`:
  267 ok; the same `-k Literal -k ReadOnly -k Held -k GroupLoop` on test_lint_mutate.py: 7 ok.  Whole suites: NOT run.
- `run_tests.py --check-headers`: 16625 ok.

## The fixture (snap_mb_range_lit_consume, from S/frozen/c2/cerastes-vir-selftest)
Against frozen/base's emission: the six rows (value, flag, `assert acc(lvloc(block_of(LIT_1())).lv, write / 2)`, at the
`while` and at the body's end), their six map entries, the two `// expect:` header lines of the Viper renumbered by 3 and
the later map lines renumbered.  Against the file in the tree (M4.6, f7524d0bf9) it also carries what the lowering changed
since: the least-fraction amounts `kr_0__0`/`lm__` and reworded header.  HeldSnapshotTests 9 ok, HeldClassTests 3 ok,
lint clean.  Original: S/lint-owner-2/fixture-orig/.

## The two tests (tests/memory/negative/)
| test | expect | c23 | c++20 |
|---|---|---|---|
| heldgroup_loop_two_literals_after_live_keep.c | permission @ L22 (`while`) | that one error, 6.0 s | the same, 6.1 s |
| heldgroup_loop_two_literals_live_keep_inside.c | permission @ L25 (closing brace) | that one error, 6.5 s | the same, 6.5 s |
`F=c2 S/tools/lane_verify.sh <file> --std=..` (S/lint-owner-2/lane.sh, lane.log).  Their twin line names
heldgroup_loop_literal_without_keep.c (one literal); no two-literal positive was written.

## Lint runs (`python3 W/scripts/lint_viper.py -j 1`)
| files | lint | result |
|---|---|---|
| c2-regen: every file that differs from S/c1/vpr = every file with the permission liveness row (62) | final | clean |
| the four lane runs' Viper | final | clean |
| c2 self-test: the 15 files that differ from g2a's | final | clean |
| g2a: the 22 changed, the 25 new tests both modes (50), 606 held-with-loop, self-test (6226) | before the form change | clean |
| S/c1/vpr whole (19943) | before the form change | NOT FINISHED at hand-back (over 77 min, 63 CPU min) |
| c2-regen: the 479 other files with a return/call comparison and a loop | final | clean |

**The open run.** `python3 W/scripts/lint_viper.py -j 1 S/c1/vpr > S/lint-owner-2/lint-c1.log` is still running (my
background task; it prints only at its end; it may die with my hand-back).  Stop:
`S/tools/stopours.sh --match s21/s1/c1/vpr`.  If the log stays empty, rerun that command.  Its result covers the files
without the row (identical in c1 and c2).  Any finding in it: lint the same file of S/base/vpr with the lint of
6a648313a2; the base's corpus lint was NOT run (needed only for findings).  What the form change does to a file without
the row is nothing by the code (the new kind matches only the permission row), and the 479 + 62 + 15 + 4 files above were
linted with the final text.

Gate size over the 606 held files (S/lint-owner-2/gate.py, before the form change): 286 methods not keeping, 8 "may" only
without rows, 22 surely with rows, 0 with rows that the lint only calls "may".

## The exact command for the two whole suites (from a checkout C of these files, N jobs)
```
python3 -c "import sys; sys.path.insert(0,'C/scripts'); import run_selftests as r; r.table_problems=lambda t: []; sys.exit(r.run(r.Table(r.HERE, ('test_lint_viper','test_lint_mutate'), r.SPLIT, r.ALONE), N))"
```
`run_selftests.py` has no option for a part; this drops only its "every suite is listed" check.  Its construction was
tried, the run was not.  The files: scripts/{lint_viper,lint_mutate,test_lint_viper,test_lint_mutate}.py and
scripts/testdata/held_snapshots/snap_mb_range_lit_consume.{vpr,vpr.map}.

## What a wrong encoder could still do unseen (all fail closed: exit 3 by the invariant, never `verified`)
1. (was gap 1) Left: a callee with a `live` atom AND some `requires` cell at `write` (an `owns` elsewhere in the same
   contract) is only "may": its rows may be missing at every loop.  Also a guarded range whose guard the emitter would
   fold into the quantifier (not the form probed).
2. (was gap 2) A keeping form `contract_keeps` does not read.  `live` is now read; no other found in the corpus.
3. The former gap 3 (a guarded callee that gives back) is none: the lowering writes rows for it.
4. A `package` between the entry rows and the `while` is stepped over.
5. At the entry, literal rows before read-only rows are accepted.
6. The message text is not read, only the category and the reason.
Not covered: E4 (held, question 2304; S/lint-owner/e4.diff not applied; it predates the fixture's re-emission and the form
change, so its fixture hunk will not apply).  Part 2's lint side (`wea_snapshots`): not mine, not looked at.
counsel: no call.

## Addendum after the hand-back
The open run finished: `lint_viper: 19943 files clean` over S/c1/vpr (S/lint-owner-2/lint-c1.log; the lint before the form change).
No finding, so no base-lint comparison is needed. The lint text is final; nothing of this report is open.
