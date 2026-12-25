# Audit KL (S14 session 1): the lint of Part K

**Verdict: NOT CLEAN. Two blocking holes, one rule closes both.** The item-6 rows are read for their text and their block, not for their place, and the lines the kept rules accept are blank for the older rules
that keep leak rows last and alone. So a text whose list leaks after the row that would report it lints clean. Everything else I tried on the wand itself is refused.

Snapshot 629df4ee (parent a2c9915b). [R] = run or read by me; [I] = inferred. No Silicon run was made (the briefing gives none). Tools in `work/`, accepted mutants with their maps in `mutants/`.
Corpus: the 7 fixtures and the 87 `.vpr` of `lint-owner-b/kfinal` (84 of the 94 hold a wand; all lint clean [R]). `test-mutator-b/kpos` and `kneg` are from an older binary: their maps have `internal` where the record
now has `leak`, and the lint refuses them, rightly [R]. The frozen `k1` binary writes the same bytes as `kfinal` for the two programs I compared [R].

## Blocking

**B1. A give-back (or a step) may stand between or behind the leak rows.** `scripts/lint_viper.py:25283` hands the older rules a view in which every accepted line of a walk is blank. The two rules that say "from the first leak row on only leak rows"
(`:8006` at a method's end, `:8871` at a predicate loop's back edge) therefore do not see a give-back there, and `lint_kept_walks` has no rule of its own about it.
- Accepted, token-level check included [R]: `mutants/H2_end_own_list_loop_walk_keeps.vpr`: the walk's give-back moved to between `assert forperm x: Ref [PL_node__0(x)] :: x == null` and the wand's row. Same for `H2_end_*` (3 more programs) and `H2_loop_*` (the back edge of an enclosing loop, 3 programs).
- Effect [I]: a wrong program verifies. The function has no `ensures`; its expected error is `leak`. At K1's row and the ordinary row the list is inside the wand, so both pass; the give-back then puts `PL(w_h)` into the state;
  the wand's and wrapper's rows pass because the wand is used up. The whole list leaks unreported. One displaced block is enough. One Silicon run of that file settles it.

**B2. The item-6 rows may stand anywhere directly in their block.** `row_lines` and `k1_row` (`:24867`, `:24876`) search all lines of the loop's block (`:24915`).
- Accepted [R]: the walk's own wand row and wrapper row as the first lines of the body, right behind `w_p := v` (`H1_own_rows_atop_body.vpr`; in `a1_last` the wand row is accepted before lines 109-110, 113, 116-120, 123-129, 167-169, 211-212);
  all three rows of an enclosing loop at its top, behind the ghosts' resets, where they hold trivially (`H1_enclosing_*`, 3 programs); the same rows before `label l_cont__1`, so that a `continue` jumps over them.
- The base's rules refuse the same move of the ordinary `forperm` rows [R], so this is weaker than what stands today.
- Effect [I]: record 0077 item 14 rests on the row after the step ("the old wand then keeps other arguments and item 6's row reports it"). With the admitted freedom of a give-back's place it is a plain leak: `H1P_*.vpr` (`nodes_churn`, the enclosing rows atop, the give-back behind the loop) is accepted and leaks one list an iteration.
- Not in the lint-owner's admissions, and no test or `lint_mutate.py` class moves a row or puts a statement behind one.

**One fix for both** (prototype `work/fix.py` [R]): on the text as written, not the view, in each judged block (a method's end from `label l_end`, the walk's own loop, each enclosing loop) every line from the block's first leak row
(token, `PL_`/`P_`, K1, wand, wrapper) to its closing brace is a leak row or an `exm_` snapshot. It refuses 0 of the 94 texts and 0 of 21 self-test and regeneration files with a wand, and all 13 mutants of B1, B2 and the misplaced step. Owed with it: tests that move each row and the give-back, and a `lint_mutate.py` class.

## Should fix

**S1. `viper_mutate.py` does not check what the admission says it checks.** Record 0077 item 13, the docstring and the test's comment name it as the check of WHERE a give-back stands. Its 8 classes (`scripts/viper_mutate.py:87`) drop or weaken a line; none moves or drops a block, and nothing in it names a wand [R].
What does check the place is the must-verify tests and the rows of item 6 (a missing or late give-back is a false `leak`), so B1 and B2 must be closed first. Either add the class (give-back block dropped, moved to the next place) or name the real check. The sentence for `internal/notes/s9.md` is not there yet [R].

**S2. A jump out of the walk is not default deny.** `_kept_jumps` (`:25111`) reads only `goto l_brk__N` and `goto l_ret__N`. A `goto l_cont__1` to the enclosing loop's label, or `goto l_user_x__1`, from inside the walk with no step and no `w_c` is accepted [R] (`work/t13.py`). The encoder writes none [I]; it fails closed at item 6's rows [I]. The report's
"all `goto` but to a label inside the loop" is not what the code does. Refuse any other `goto` that leaves the walk.

## Notes
- N1. Accepted though not an encoder form, each fails closed [I]: a second step and `w_c` in a landing whose jump has them already; a step and `w_c` before a method's last `goto l_end`; in a landing, the step behind the give-back or moved into the inner loop; a give-back twice, under a condition of the program, or behind the enclosing loop.
- N2. `_KEPT_STATEMENT_RE` (`:24540`) does not know a method call: `assert <row> f_x(..)` passes the per-file rules on a step's or give-back's row. The token-level check refuses it (2 statements on a line) [R]. Same for ordinary rows, before Part K too.
- N3. `_kept_links` does not see a call with several targets that writes the cursor (`t, v := f()`); the link row still asserts the value [I].
- N4. The position of a step's row is not read except in a landing (9a(5)): a link row mapped to line 1 is accepted at the back edge.
- N5. No fixture holds a walk inside a walk. I dropped each of the 8 item-6 rows of `own_walk_in_walk_other_subtree` and exchanged own-shape and `:: false` rows: all 11 refused [R]. A fixture would keep that.
- The lint-owner's two choices: rows of the measure behind the wand (only lines with no permission, wand or instance) and K1's row as `!=` conjuncts: both sound to admit; the record needs a half line for the first.

## The four questions
1. **Accepted beyond the base:** B1, B2, S2, N1. Refused [R]: sides swapped (everywhere, or at the entry), other pointer or predicate, half amounts, wrapper with another body, a second wand invariant, the guard changed, each script line dropped, the link row dropped, weakened (`|| true`, `|| v == null`, `==>`), re-aimed or with one more link,
   the back edge's step twice or before the advance, a step in another walk's loop, a give-back in a loop not around its walk or inside its own, `package`, `apply`, `unfold`, `exhale` of a wrapper elsewhere, a wrapper in a contract or measure, ghosts read or assigned elsewhere, the cursor assigned between entry and loop, rows inside an `if` or jumped over by a `goto`, map entries dropped or `internal`.
   The hole of the lint-owner's draft (report 1, section 3) is closed: `inhale`, `assume`, `:=`, `label`, `goto`, `var` behind a row are refused.
2. **Drops not seen** (`own_list_loop_walk_keeps`, each line, against the base text with the base lint [R]): 48 new ones, all `assert` rows of the fold of `w_p` before and after the link row or of the give-back's fold on demand: class `assert-dropped` of `viper_mutate.py`, and Silicon's `fold` fails without them [I]. Nested blocks of a step dropped all together: accepted, fails closed.
   Over 71 walk programs of up to 1500 lines, each line and block of the walk's own machinery dropped, one at a time: 2779 mutants, 38 accepted, all of one kind [R] (`t6.txt`): a whole give-back where the method has another one. That is the admission of S1: false alarm, not a wrong proof [I]. No ghost, entry, invariant, step, link row, script line, `w_c`, wand, wrapper or K1 row can be dropped unseen.
3. **Landings:** no rule was widened [R, the whole diff of `lint_viper.py`]; the walk's lines are blank there, for any walk of the method, not only the one the jump leaves (N1). 9a(5) still reads them (a landing's step row with another position is refused [R]).
4. **Time:** 260 random files of `base/vpr`, alternating in one process: base 29.9 s, new 30.9 s (+3 %), no verdict differs [R]. `lint_kept_walks` is 0.3 s of 6.3 s on the largest walk (6941 lines) [R]. The lint-owner's whole run: 697 s with 4 processes, 16086 files clean [R, his log]; I did not repeat it, and he has no time for the base.

## Not determined
- That `H2_end_own_list_loop_walk_keeps.vpr` verifies in Silicon: one run of that file settles it. The hole in the lint does not depend on it.
