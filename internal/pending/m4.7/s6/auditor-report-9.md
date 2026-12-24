# Re-read L2: the final lint of Part L (2b89274e95 against ct)

I wrote no `.md` report file: my role bars it, so this text is the whole report. `W` and `S` are as in common.md, and `A` = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s6/audit-l2`. Marks: [R] read or run this session, [I] inferred. Time used: 04:07Z to 04:25Z.

## Verdict

- **Audit L's items 1 and 6 are closed**, for the second and the first cell, a plain argument, a landing, and the result at a return.
- **One blocking item for the lint.** It accepts a contract list that no state satisfies, and the base lint refused that list. The method's body then verifies vacuously. The fix is one condition.
- Two should-fix items, each a few lines.
- I found no file with a missing or weakened row of a two-instance or three-instance list that the lint accepts.
- `scripts/lint_viper.py` and `scripts/lint_mutate.py` in W are identical to c14. [R: `git diff --stat`]

## Blocking

1. **A plain instance over the place's own pointer is accepted beside the instance over the place.** [R]
   - **Where:** `lint_place_lists`, `scripts/lint_viper.py` about lines 9414 to 9430. A second instance is admitted when its predicate matches; its argument is not compared with the cells.
   - **Files:** `A/hand/sink_self_line.vpr` and `A/hand/sink_self_clause.vpr`. They are `pred_place_sink.c` (C23) with this added to the `requires` of `f_sink__3`, which already holds `owns(*n)` and `nodes(*n)`:
     `acc(P_nodes__1(p_n__0), write) && ((p_n__0 != null) ==> acc(lvloc(block_of(p_n__0)).lv, write))`
   - **Result:** the new lint says clean. The base lint refuses with "holds a second instance beside the instance over the place" and "an atom beside an instance over a place".
   - **Why it matters:** `owns(*n)` already holds `acc(lvloc(block_of(p_n__0)).lv, amt_0)` with `none < amt_0`, and `acc(p_n__0.v_..)` makes `p_n__0` not null. The list therefore asks for more than `write` on one cell. This is the case item 14 names ("two liveness lines on one cell"). [I: by arithmetic; not run through Silicon]
   - **Reach:** the encoder should not write it, since `n` is a `T **` and the predicate takes a `T *`. [I: encoder not read]
   - **Fix:** refuse a plain instance whose argument is the `cell` of one of `cells`.

## Should fix

2. **The map category of the two counted leak rows at a function's end is no longer checked.** [R]
   - **Where:** `lint_instance_lists`, about line 9749, checks only the message words. `lint_predicates` skips the lines in `counted_lines`, so its rule "`assert.failed` with the category `leak`" does not run on them.
   - **File:** `A/hand/leak_category.vpr` (`pair22_two_nulls` with both entries set to `internal`) is clean. `permission` is accepted too, on every file I mutated that has these rows. A missing entry or a wrong error id is still refused.
   - **Control:** the plain row `<= write` keeps the check, and the base lint names it on this file.
   - **Effect:** a leak would be reported under the wrong category. No wrong program verifies.
3. **`f__wf`'s guard row: the values of two places may be one ghost** (report 2's limit 3). [R]
   - **Where:** `ghosted_guard` and its use at about line 10041.
   - **File:** `A/hand/guard_other_place_ghost_self.vpr`, made from `pred_pair_swap.c`. The getter guards are cut from `a.v == a.v || a.v == b.v` to `a.v == b.v`, and the four `f__wf` rows are cut to `h0 == h0`. The new lint says clean.
   - **Why it matters:** the honest row `h0 == h1` is the one Viper would fail. `h0 == h0` holds always, so the row that guards against a wrong guard is gone, and the contract reads the getter's default value 0. [I: not run through Silicon]
   - **Reach:** it needs two wrong places in one emitted file.
   - **Fix:** distinct values must match distinct ghosts.

**The fixes, tried** in a private copy, `A/fix/scripts/lint_viper.py` (`diff` it against `A/new/scripts/lint_viper.py`). They refuse all four files above, and 365 of 365 emitted files stay clean. The 365 are the self-test's `pair22`, `place_instance`, `predbody`, `seqb_pair` and `partc_pair` files, Audit L's probes, Part L's C tests, and the pair, place and getter `pred_*` files of `l1/vpr`. The whole of `l1/st` and `l1/vpr` was not run. Each fix needs its own test and mutation class. The copy also tightens `EMPTY_IF_RE` (note 5), which is optional.

## The four questions

- **(1) Items 1 and 6: closed.** [R]
  - `cell2/*.vpr` and `cell/two__cell.vpr` are refused with item 15's message.
  - I made 787 consistent term replacements, in the call and all its rows or in the rows of an exit, over `a1_pos`, `b1_pos`, `d1_pos` and `g1_pos`.
  - At a call, a plain argument is accepted only as a name of the method or `null`. A cell is accepted only in item 15's shapes.
  - At a return and at both exits of a method with a landing, only the clause's own text passes. `res` replaced by anything else is refused; redundant parentheses pass.
  - A cell whose root is an undeclared name passes the lint, because item 15's pattern takes any identifier. That is older, and Viper refuses the name.
- **(2) Accepted now and refused before:** items 1 to 3, and nothing else found. [R]
  - I ran the same mutants through both lints on 11 files that the base finds clean: strict pairs, three instances, a predicate without the null test, trees, one place, loops.
  - The only new acceptance was item 1. In the lists of two or three instances the new lint refuses many mutants that the base accepted.
  - Limit 2 of report 2 (`beside`) concerns `assert` rows only. The callee's precondition is still Viper's own check, so I see no wrong verdict there. [I]
- **(3) A row missing because another rule "already refuses" the list: no.** [R]
  - The exemption in `judged_list` and the refusal in `lint_predicates` use the same function (`block_site_roots`), the same lists and the same "has a body" condition.
  - Eight probes with a token or a liveness site of the name, with the counted row kept and dropped: all refused.
  - A missing or second `label l_end` is refused by `lint_leak_row_presence`. [R: read]
- **(4) Vacuity.** [R]
  - Refused in every list tried: a second liveness line (in the clause, on its own line, reworded, or half an amount), an unguarded one, a doubled unit, a unit under a guard or with another amount, a doubled cell, and a second amount on one cell.
  - Accepted: item 1.
  - Also accepted, by the base lint too: a clause `requires false` or `ensures false`. That is not Part L's.

## Notes

4. **Both cells of a list under one amount formal** (`amt_0` twice) are accepted. The list stays satisfiable, so nothing is vacuous. [R; satisfiable: I]
5. **`EMPTY_IF_RE`** (`^if \(.*\) \{ \}$`) also matches `if (c) { x := y } elseif (d) { }`. The token check refuses that line on the command line, so it is no hole today. `[^{}]*` for `.*` would be exact. [R]
6. **Doubling** the first separation row or the last liveness row of a block is accepted, though the docstring says "once". It is harmless. The message texts of the separation, held and liveness rows are not read. [R]
7. **Audit L's item 5** (a loop's instance rows) is unchanged: the same four of its 303 mutants are accepted. [R]

## Reproduced, and not

- **Reproduced:**
  - Audit L's 303 mutants, 299 refused.
  - `InstanceListTests`: 13 tests OK. `PairClassTests`: 3 tests OK.
  - 365 emitted files clean on the new lint.
  - More than 4,000 row, map and clause mutants of my own over 18 files (`A/mut.py`). No dropped, weakened or moved row of an instance block is accepted.
- **Not run:** the full `test_lint_viper.py` and `test_lint_mutate.py`, the lint over all of `l1/st` and `l1/vpr` (report 2's 5,197 and 15,444 files), `check.sh`, Silicon.
- **Not determined:** whether the encoder can reach item 1. Reading the type check of a predicate's argument in `encode.cpp`, or one C probe with `nodes(*n) && nodes(n)`, would settle it.

I wrote only under `A`, and none of my processes is left. [R: `ps`]

