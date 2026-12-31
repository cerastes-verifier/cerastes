# lint-owner-3, report 1: Commit 2L (the lint of Part 2's Viper)

W = .claude/worktrees/s21, S = W/build/s21/s1. Rules written against S/p2src 9abb4e5424.

## Outcome
Both rules stand, with tests and mutant classes. No existing assertion changed; Part 1's lint (ro_body, lint_literals,
loop-row tests) untouched. No finding on any emitted file linted. No mutant survivor. Nothing of mine is running.
The whole-corpus run: started, then stopped on your word (stopours), no result. The two whole suites: not run.
No verifier run; no counsel call.

## The rules (W/scripts/lint_viper.py)
- `lint_carried_places`: `lpb_`/`lob_` declared as a Ref/Bool pair; one adjacent pair of assignments directly before the
  loop, one in its body (not an inner loop); `lob` = `guard && (p != null)` (or `p != null`), at the end `t`, `u` each
  assigned once in the body from the same pointer and guard texts; the pair after every `u ==>` row and after the liveness
  row, no read of the ghosts between `t :=` and the pair; both conjuncts once in that loop, and the site's own
  `guard ==> p != null` over the same guard; every other use is `(lob && ((A == B) && true)) ? A.f : null` with B the cell
  in `lpb`'s block; no `inhale`/`assume`; no `epb_`, `eob_`, `vsb_` of the same site.
- `lint_fill_flags` (`wef_` and `wea_`): Bool; one constant start (`true`/`false`) directly before its loop; the flag
  taken at most once, under one `if`, between start and `while`; an invariant of that loop names it and keeps the taken
  flag under it; no other loop's invariant names it.
- `wea_snapshots` now accepts `false` (it refused it, but only where a `forall` line made it look).
- Not seen in any emitted file: the unguarded form `lob := p != null` (from `wblock_on`; Part 3's user site).

Mutant classes (lint_mutate.py): 15 `cg-`, 6 `ff-` (CG_CLASSES, FF_CLASSES).
Tests: CarriedGhostAndFillFlagTests (8, test_lint_viper.py), CarriedGhostClassTests (4, test_lint_mutate.py).

## Measured
| what | how | result |
|---|---|---|
| fixture CARRIED_VPR mutants | CarriedGhostClassTests | 31 (25 cg, 6 ff), all refused by a record-0087 rule |
| fixture part_d/loop_owner_global | same | 12 ff, all refused |
| carried files (emit/o2, emit/drafts, 2 of corpus-o2, 2 probes), final text | S/lint-owner-3.run.py | 142 files 0 findings |
| corpus-o2 files with wef_/wea_/lpb_ (before the last edit, which only narrows the carried read) | same, S/lint-owner-3.flags.lst | 200 files 0 findings |
| mutants of 9 emitted files (b_ok; drafts null_owner do/break/goto/continue, move through_pointer/variable/struct, owner_nulled), whole lint | S/lint-owner-3.mut.py | 29 to 43 each, 0 survivors (5 of the files ran before the class cg-guard-everywhere and the site-clause rule) |
| probe S/lint-owner-3/probes/two.c (two carried sites in one loop, a chain, a nested loop), the two rules alone | S/lint-owner-3.fast.py | 252 mutants per mode, 0 survivors; lint clean |
| lint_mutate: Witness, Verdict, Lend, CarriedGhost, GroupLoopRow classes | test_lint_mutate.py | 30 OK |
| lint_viper: PartDLoopCarrier, WrittenPart, LoopPlace, HeapView, CarriedGhostAndFillFlag, HeldGroupLoopRow | test_lint_viper.py | 68 OK |
The two rules take 0.4 s on the 616 KB probe.

## For the coming closure ghost
The guard is read as all of `lob`'s entry value before the null test, and must be the same text in `u :=` and in the
site's clause; a new Bool conjunct inside the guard needs no change there. A conjunct after `!= null`, or one in the
clause but not in `lob`, is refused. To add then: the new ghost's own rule (Bool, one assignment before its loop, from the
state, no other) and its mutants.

## Gaps (the lint cannot see; each fails closed, none can give `verified`)
1. Which constant a fill flag starts with: the reason is a heuristic over the C++ loop (stores through a pointer value,
   callees' contracts, whether the loop may allocate) that the text does not show. The flag only guards conjuncts that
   Silicon proves. Program (not run): a loop `n = i; free(a.b); a.b = malloc(sizeof *a.b);` with `n` an int, `a.b` owning
   a block with one int that nothing reads: a start `true` reports `uninitialized` on this right program, `false`
   verifies, and only the constant differs. A wrong `false` loses the later read of the cell.
2. Which sites must be carried: a written pointer given entry ghosts `epb_` (tests/memory/owning_field_loop_chain_null_owner.c)
   fails its back-edge row "points to another object"; a site given no places fails at the read's permission.
3. A pointer wrong in all of the ghosts' texts and the site's clause at once is not compared with the site's permission
   clauses; Silicon proves those for whatever pointer they name.
4. Record item 2's read-guarded splits after `break`/`goto`/a `do` exit, and the order of the sites, are not checked
   (a slip is a permission error at the split or the read, or exit 3).

## Files
W/scripts/{lint_viper,lint_mutate,test_lint_viper,test_lint_mutate}.py (diff against S/lint-owner-3/*.py, the files as
received). State S/state/lint-owner-3.md.
