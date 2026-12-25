# lint-owner-b, report 2 (S14 s1): Audit KL's items, w_r, on Commit 1's final binaries

**Outcome: all of the coordinator's items 1 to 5 are built; every proof passes. No open decision.** [R] = run or read this session. The re-read can take the worktree as it stands.

## 1. Audit KL (all in `lint_kept_walks` and its readers, on the text as written)
- **B1, B2** (one rule): from the first leak row of a judged block (a method's end from `label l_end`: every line; the walk's own loop and each loop around it: from the first leak row at the body's own level) to
  its closing brace stand only leak rows (`assert forperm ..`, `assert perm(P(..)) <= write`, the accepted wand, wrapper and K1 rows, `exm_` snapshots). So no step and no give-back between or behind them, and no row early
  or before a label a jump lands on. Tests move each row, the give-back and the step; classes `kept-row-moved`, `kept-give-back-behind-rows` (`Mutant.carry`: a moved line keeps its map entry).
- **S2:** every `goto` in a walk's loop to a label outside it, but the test's and the loop's own `l_brk` / a `return`'s `l_ret__N`, is refused (unknown labels too).
- **N1, refused now:** a step at a jump that is not in the walk's loop before the leaving jump, nor in the landing of a `return` out of an inner loop (so: a second one in a landing, one before the method's last `goto l_end`, one moved
  into the inner loop); a landing's step behind its give-back; two give-backs of one walk in one landing, or in one block with no `goto` between; a give-back outside the loop around its walk; a give-back in a block that holds
  neither the walk nor, behind it, a `goto l_end`/`l_brk`/`l_cont`.
- **N3:** each target of a multi-target call is a write (so the cursor written by a call is refused). **N4:** the rows of one step have one position, at the back edge that of the rows behind them.
- **N5:** fixture `walk_in_walk` (a walk of a second list inside a walk).
- The measure's rows behind the wand (report 1, section 4): as accepted there.

## 2. w_r (question 1417)
`var w_r_n: Bool` right behind `w_c_n`; `:= false` with the other ghosts; `:= true` between `w_h_n := v` and the entry `package`; the give-back's guard `if (w_r_n && (perm(W(..)) > none)) {`. Any other place or value is refused; class `kept-ran-ghost`
(conjunct dropped, reset dropped, `true` for `false`). Question 1420 is not taken: nothing changed for it, no reduced-depth text is in the tree [R].

## 3. What stays admitted (each listed; none seen to be refusable from the text)
- WHERE a give-back stands within those bounds: a second one in another block that holds the walk (or behind a jump in the same block); a landing's give-back dropped; a give-back under a program condition whose block then jumps (it reads like a `return`'s or `break`'s).
- A `for (;;)` walk whose first jump is the user's `if (!x) break;` is read as the test.
- The rows of a step's and a give-back's fold that name no predicate (the audit's 48: `viper_mutate.py`'s `assert-dropped`).
- The sentence in `$S/rec/commit_1.py` for s9.md claims no more than this. It does say `viper_mutate.py` checks the PLACE of a give-back: that is true only with the test-mutator's S1 class.

## 4. Proofs [R]
- `testdata/part_k/`: 8 programs, regenerated from `$S/wbin/` (Commit 1), unedited (`lint-owner-b/fx-final.sh`), 2.1 MB; lint clean.
- `$S/k2/vpr`: 16088 files clean; `$S/base/vpr`: 16086 files clean; `$S/k2/st`: 5296 files clean (all with the token check). 102 walk drafts and tests from `wbin`: clean.
- The audit's 20 mutants: all refused, one by one. They predate `w_r`, which I added to them by rule (`lint-owner-b/conv.py`), so each still has its own one fault (messages in `mut-conv.log`).
- `test_lint_viper.py`: 3012 tests, 244 classes, all rc 0 (`KeptWalkTests`, 34, rerun on the final fixtures). `test_viper_tokens.py`: 125 ran, OK (1 skipped). `test_lint_mutate.py` whole: 155 ran, OK.
- Not run: `run_selftests.py`, `run_tests.py`, `test_viper_mutate.py` (the test-mutator's), any Silicon.

## 5. Counsel calls
None.
