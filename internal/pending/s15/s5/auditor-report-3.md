# Audit L3 (Opus, 2026-12-28, 18:43Z to 19:14Z): Audit L2's fixes in the lint, snapshot l3 = 985e9b7ae2 (lint_viper.py ea89aefa4aaa)
**Verdict: nothing blocking. B1's three faults, SF1 and SF2 are closed as reported, and no right text that l2 accepts is refused. Three should-fix: SF-A and SF-B are accepted by l3 and were refused by l2 (one expression with two holder calls); SF-C is a reading of SF1 that is too wide.** A fix of SF-A and SF-C was tried (`trial.diff`, 5 lines). No wrong verdict of the tool follows from any of them [I]: Silicon checks the lent amount at the call.

[R] = run by me; [I] = inferred. No Silicon run. Under `$S/audit-l3/`: `src/` programs, `g/` their texts (`frozen/c7`, through the hook), `x/p*.py` the edits, `x/s3-*.txt` the one-line mutants, `fix/` the trial.

## (1) B1: the runs
**Closed [R]** (reports of l3; l2 had 0): (a) the second call's amount over the first call's place: `two_store.c` 8, `two_st.c` 8. (b) the first call's count in a range row of the second: 1 for each of the two rows, both files. (c) the first call's guard in `dg.c`'s second call: the argument 3, the holding rows 9, amounts and argument 21, all of them 24.
**A dropped liveness row is always seen [R]:** each of the 58 liveness rows in the callers of 11 texts replaced by `assert true`: 3 to 86 reports each; the next call's row never fills the gap silently. A second call's whole group moved before the first call: refused in 3 texts.
**Forms read, right text clean and its faults refused or as in l2 [R]:** two statements, two and three calls in one expression, nested calls, a callee that holds two blocks beside callees that hold one, `if`, `&&`, `?:`, `switch`, `goto`, `continue`, a loop's body and its condition, holders beside callees that hold none or a `static` local, a caller that holds the block itself.
**One-line mutants against l2 and part-p** (`x/sweep3.py`): 2,293 over 7 texts (`two_store`, `two_st`, `dg` whole; `expr`, `blocks2`, `nest`, `loopb` sampled 1 in 3 to 1 in 9). 26 are clean in l3 and refused by l2, all in `blocks2.c`: SF-B. The run over `ifc.c` was stopped for time.

**SF-A (31424 `ro_run_lines`): the lines between two holder calls of one expression are in no run.** `f = two(gp, 1) + rng(gp, 2)`: a second assignment of `rng`'s amount between the two call lines, `t__29 := perm(lvloc(block_of(t__27)).lv) / 2` or the row without its own terms, is clean in l3; l2 gives 1 and 3 reports [R, `x/p3.py`]. The lowering writes no such line there today, so it takes an inserted line. Fix, tried: the run also takes the lines from the last holder call inside its span to the call. Test and mutant class owed (`ro-gp-other-call` has none that inserts).
**SF-B: a call's line is not tied to its own rows.** In `blocks2.c`, clean in l3 and refused by l2 [R]: the second call takes the first call's amount or place (`f_rng__0(t__27, t__28, t__4)`; l2: 7 or 2), a range row stands over another call's place (l2: 1). In l2 the refusal was a side effect of mixing the calls' words [I]: with two statements (`two_store.c`, `two_st.c`) the same edits are clean in l3, l2 and part-p [R]. It is L2's N3, and now nothing sees it. Fix [I, not tried]: in a run, the place and the amount of the range and holding rows are temporaries that the call's own line takes, and each such argument has its rows there.

## (2) SF1: the cover's guard
**Closed [R]:** `(true)`, `(false)`, the negation and the other atom's guard, in the clause, the exit row and the definition check, over 14 texts (`x/p4.py`): 189 edits refused, 6 clean:
- **SF-C (29165): a loop's carried row counts as an atom's guard.** `invariant (p_p__0 != null) ==> acc(lvloc(block_of(p_p__0)).lv, kl_..)` is no atom, but `ro_cover_guards` reads invariants too, so in a function with a loop `(p != null)` passes as the guard of `p`'s cover where the atom's is `c != 0` (`sf_loop.c`, 3 edits). Fix, tried: read `requires` and `ensures` only (a range atom in an invariant is refused by the front end); the 3 edits are then refused.
- Note: the guards are pooled over the method. Where `requires` says `c == 0 ||` and `ensures` says `c <= 0 ||`, the `requires` guard passes in the cover of the `ensures`, its exit row and the definition check (`sf_diff.c`, 3 edits). Both arms read one cell; the cost is a weaker bounds demand in `__wf` [I].
**Right texts:** a parameter named `threshold` is clean now (l2: 2 reports), and so are `cerastes_old` in the guard, nested guards, `&&` and `||` guards, `owns_range`, two pointers under two guards [R]. Two atoms over ONE pointer under two guards: the front end refuses a range beside a cell atom and the same cell twice; two members of one structure under two guards beside a `const` read: 2 and 3 reports, the same in l2.

## (3) SF2: the tie
Closed [R]: 15 wrong ties refused (one or two pairs of parentheses, blanks inside, either side wrapped, reversed, conjoined, guarded); the right tie in parentheses is clean. Note: without blanks round `==` (`..+ 1)==hv_0_post`) a wrong tie is clean; the emitter always writes them [I].

## (4) Right texts
- L2's 378 texts: 378 clean [R]. The fixtures of `part_sp`, L2's and lint-owner-b's texts (70 files): the same files refused as in l2, none new; `g_old.c` is clean now and `c_field.c` has 2 reports for 3 [R]. My 40 new texts: none clean in l2 and refused in l3 (26 clean, the others refused by both) [R].
- The trial fix (both parts): 120 files clean, fixtures `ro_*` and 60 of the 378 among them [R]; not run over all.
- Six test classes on the snapshot (PointerGlobal 22, GuardedRow 8, OwnTie 3, RoGuard 4, WfOwnTie 1, RoGp 3): OK [R].

## Older, the same in l2 [R]
- False refusals: a conditional holder call beside another one, `cell(gp) + (i == 2 ? cell(gp) : 2)` in either order (`br1.c`, `br2.c`: 69 reports, l2 60): the rows of the call behind the branch stand before it. A range lend beside a further call in one expression (`nest2.c`, the `lm__` rows): known.
- One of the three `> none` rows with a wrong guard is enough to let that guard into all the call's amounts (`dg.c`, `x/p5.py`): L2's N2 needs one row, not all. Asking that a place's `> none` rows agree would close it [I].

## Not reached
The 1,450 and 1,425 texts of lint-owner-b's logs (not repeated), the two whole suites, the sampled-out mutants, `ifc.c`'s sweep, C++ texts of my own.
