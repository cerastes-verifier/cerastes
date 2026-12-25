# Re-read R1 (Opus), S14 session 1: Commit 1's final cut k3 (06f4ee109a) against k1 and kl1, 2026-12-25 03:28Z to 03:53Z

**Verdict: no wrong program verifies by what changed; nothing blocking for soundness. One should-fix before Commit 1: the new lint rule refuses Viper that the encoder writes for a correct program, so the first test or doc example of that form turns `check.sh` red.**
[R] = run or read by me this session; [I] = inferred. `S` = build/s14/s1; `A` = S/audit-r1. Lint lines are of k3's `scripts/lint_viper.py`, source lines of `S/k2-wt`.

## Blocking
None.

## Should fix
1. **The lint refuses a `return` that stands directly in an outer kept walk, behind an inner walk and before the inner one's place** (`scripts/lint_viper.py`, `_kept_jumps`: the check of `jump_steps` in a landing, and `if not in_inner_loop(g): if not stepped(g)`).
   - [R] `A/d/d1_return_behind_inner.c` (`if (u != NULL) { return 2; }` behind the inner walk over `u`): verified by frozen k2, and its Viper gets 2 problems. So do `A/c/w3` (verified) and `A/e/e4`, `e6`, `e7` (the last behind a `switch`). The lint that Audit KL read accepts d1's text (ghost taken out by rule): this is new since then.
   - Cause [R]: the jump's actions are [give-back of the inner, step of the outer, give-back of the outer]. `ret()` (`src/vir/lower.cpp:23973`) puts a step before the `goto` only if it is the FIRST action, so here it stands in the landing, behind the inner give-back. That order is right; the lint wants such a step in the jump's own block.
   - Why nobody saw it: `S/k2/vpr` has only 6 files with a walk among its 16088, and no walk test or draft has this form (all 204 regenerated walk files are clean, token check included [R]).
   - Repair: accept the landing's step for a `return` directly in the loop only if a give-back of a walk inside that loop stands before it in the landing. Prototype `A/lint-prototype.diff` [R]: d1 and all my encoder texts clean, Audit KL's 20 mutants still refused (the same 76 problems), 8 displacements in d1's landing refused, 60 walk tests and the 8 fixtures clean. I did not run it over the whole regeneration. Owed with it: a fixture and a test of this form.
   - Record 0077 item 5 names the landing only for "a `return` that also leaves a loop inside `L`"; one more half sentence covers this case.
2. **The lint does not demand the place of the ghosts' resets when the walk stands in an `if`** (item 2's loop: `lp.head < at[0] and blocks.opener.get(lp.head, 0) == place` looks only at loops directly in the block).
   - [R] Accepted: `w_r_1 := false`, `w_h_1 := null` and the other two moved between the walk and its give-back, or behind it, 10 mutants (`A/acc/R_*`), though the message says "at the top of the body".
   - Fails closed. Silicon [R], three mutants: all four resets before the give-back gives the wand row (and a liveness row); on a leaking program (`A/c/w8`), `w_h` alone and all four moved in front of the enclosing rows empty the K1 row, and the ordinary `PL_` row still reports the leak. Older than w_r; Audit KL did not name it.
   - Repair: `any(place < lp.head < at[0] for lp in loops)`; in the same prototype, all 10 refused.

## Notes
- a. **Question 1417's reason is wrong as worded:** "the guard only gets stronger, so nothing that failed can verify by it". A correct program that failed (exit 3) now verifies; that was the purpose. The sound reason: a give-back that is skipped leaves its wand in the state, and item 6's rows report it.
- b. **`viper_mutate.py`'s walk lane has not run** (351 mutants counted, `S/test-mutator-c/lane`). Item 13 and `internal/notes/s9.md` name it as the check of a give-back's place; until it runs, say it is owed.
- c. The fixtures hold the text of frozen c1, without `w_r`. `s14_walk.vpr` calls itself "the Viper of `walk`": it is no longer what the encoder writes; say so there. The link row in `s14_link_row_fail.vpr` is a hand form (`(w_p != null) ==> ..`), not the encoder's `(w_p != null) && (..)`.
- d. The must-fail twin of `own_walk_inner_not_run` is a `null-dereference` that does not touch `w_r`; the ghost is exercised by the must-verify test and the self-test case only. Acceptable: dropping it is a false alarm, not a wrong proof.
- e. For Audit F: K2's row became `w_r ==> (perm(W) == none)`, a weaker row. The `:: false` backstops cover it, but at a kept outer loop's back edge the own-shape row stands in place of `:: false` for that shape [I]; K2 is not built.
- f. Still admitted, as the lint-owner lists [R]: a give-back dropped where the method has another one; a give-back under a program condition whose block ends in `goto l_end`. Both leave a wand on some path, which item 6's rows report [I].

## The three questions
**1. `w_r`.** The guard only gained a conjunct [R, diff]. No path found where it is wrong [R, read]: `false` at the method's start and atop every loop around the walk (`kept_resets`), `true` right before the entry `package`; no other line writes it; the walk's own loop does not assign it.
- Landings, `break` and `continue` read it in the same iteration. After an enclosing loop it is unknown, and no give-back stands there.
- [R] Verified with k2: a walk under an `if` in one and in two enclosing loops, one entered by a `for` initialization with `continue`, `break` and `return` around it, two walks in the arms of an `if` (`A/c/w2, w3, w5, w7`). Their twins without `ensures` are `leak` (`w4`, `w6`).
- [R] `own_walk_inner_not_run.c`: exit 3 on k1, verified on k2. `s14k_walk_nested_did_not_run` passes Silicon.
- The lint demands its declaration, type, both values, the entry place and the guard: every mutant refused, but for the resets of should-fix 2.
- Self-test: 5296 lowering cases, 1656 rejections, 0 problems [R].

**2. The lint. B1, B2 and S2 are closed** [R].
- Audit KL's 20 mutants (the lint-owner's converted files) are all refused by k3's lint; his log is older than his last edit of the lint, mine is not.
- About 840 mutants of my own on the fixtures: rows moved first in the body, before a label or before the give-back; rows in an `if`; a `goto` over the rows; an `exm_` line as cover; a give-back between, behind or in an `if` behind the rows, moved or doubled; every kind of `goto` out of the walk; ghosts written elsewhere.
- Accepted: the reset mutants, those of note f, and a label right before the first row, which is where the encoder's own `l_cont` stands. (12 `goto` forms of my first run stood at the method's start by my mistake; rerun in the walk, all refused.)
- N1: refused but for note f; N3, N4 refused; N5 has its fixture; N2 is caught by the token check as before (not rerun by itself).

**3. The fixtures** [R, all 12 in Silicon with the harness's options and every error reported]: each `_fail` reports exactly its one row, at its line; `s14_wand_reliance_fail` its two; `s14_walk` and `s14_link_hole` verify, and the latter says plainly that it is the hole. Diffed against `s14_walk` (six of them), each differs by its insertion alone.
`viper_mutate.py`: `walk_shapes` finds every give-back (280), step (328) and walk (222) of the 204 regenerated files; the five classes read as documented.

## Not reached
The lint-owner's whole regeneration (his log read: 16088 and 16086 files clean, run after his last edit of the lint); `test_lint_viper.py`, `test_viper_mutate.py`; the tests in Silicon beyond those named; c++20 for my programs; the prototype over the full corpus.

## My slips
A stop command of mine held a stray `pkill -P 1 -f nomatchxyz` (against the rule on `pkill`; the pattern names no program, and the four foreign java runs were still there right after); one subshell used `cd /`. One of my scripts (`regen.sh`) also uses `cd $W` inside the file. No process of mine is left.
