# Audit DL (soundness-auditor, Opus), S20 session 2: the lint of rule D

**Audited:** `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s20/build/s20/s2/lint-owner/3l-final.patch` (checkout `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s20/build/s20/s2/l-wt`) against HEAD's lint (`/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s20/build/s20/s2/base-wt/scripts/lint_viper.py`). Texts from `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s20/build/s20/s2/frozen/e1` without Silicon. Scratch: `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s20/build/s20/s2/auditor-2`.

**Verdict: nothing blocking. No text found that the patched lint takes, the base refused, and that could hide a wrong proof. One should-fix: the lint refuses right texts of e1 (closed).**

## Issues
1. **Should fix (fails closed: a right text refused). `scripts/lint_viper.py:17590`**, `loops = viper_loops(src, d)` in `below_ghost_problems`. The rule reads the view in which the rows of literal and read-only blocks are blanked (`src = lits.view(full)`, line 36641). Without `blank_ok=True` a blank line ends the loop's header, so the loop is not seen: "`li_v_i__2__0` belongs to the loop labelled `lh_0`, and the method has 0 such loops". It hits a rule-D loop whose invariants carry such blanked rows; the four programs hold a string literal, a `static const` array of characters, or `const` tables.
   - Refused texts [R]: `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s20/build/s20/s2/auditor-2/p/strlit_in_loop.c` (smallest), `const_table.c`, `dowhile.c`, `lit_nest.c`; the first two in both modes, the last two run in C23 only.
   - The base tool's text of the same four programs (C23) is clean under both lints [R], so this is new with rule D.
   - Fix tried in memory: `viper_loops(src, d, blank_ok=True)`, as lines 5781, 8271, 8777, 8896 and 23466 do. All 20 e1 texts with a ghost that I tried it on are then clean, and the hand texts of the second section are still refused on `strlit_in_loop` [R].
   - No text of `testdata/below` has a blanked row, so no test sees this: the fix needs one (`strlit_in_loop.c` serves).
   - Not determined: whether a program of the corpus has this form. The lint over the whole corpus as e1 emits it settles it.
2. **Note (fails closed).** Taken although the tool never writes it: two bounded rows with their ghosts exchanged in a loop with two indexes; a wrong count or guard on a bounded row (HEAD takes the same on the unbounded row); `k <= offset_of(B) + N` as the upper bound of a held range's row (HEAD too); a row or an `li <= i` line stated twice; in a nested loop `li <= i` with another name for the ghost (an ordinary invariant). Each line is an `invariant` that Silicon proves.

## What the patched lint takes beyond the base [R]
- On the 15 ghost texts of my first batch (C23), every line the base refuses is a bounded row; it refuses no `var li`, `li := i` or `invariant li <= i` line. So the newly taken text is the bounded row alone, and the patch adds refusals for the other lines.
- Hand texts, the map shifted with the text (`hand.py`; `names`, `nested_loops`), all refused: `assume`, `inhale` (also tagged `inhale-ok`), `requires`, `ensures`, parameter, function, axiom; assigned in the body, after the label, twice, never, under an `if` (two forms), from `i + 0` or 0, by a call; declared twice, with a value, two on a line; a `goto` or statement before the label; `li <= i + 1`, `li == i`, `i <= li`, `li <= i && true`, `free invariant`; own `li <= i` dropped; the row as `assume`, `inhale`, `assert`, in the body, or with the ghost in its guard.
- The ghost put in place of other names and numbers, one at a time (the first 12 of a line), in 5 texts (about 4,500 texts, lint with the fix of issue 1): none clean. I did not sort these refusals by their reason.
- Token mutants of every ghost line in 6 texts: no crash; the clean ones are those of issue 2.

## Older rules passing over a bounded row
Each mutant was applied to a text and to the same text without `k < li` (the form HEAD takes); "passed over" is refused there and clean here.

| mutants | texts | passed over |
|---|---|---|
| tokens of the ghost lines | names, two_index_one_loop, ptrleaf, fnleaf, nested_loops, held_guarded | 0 |
| every other line of the method (drop, double, exchange, numbers, names) | names 1,200, ptrleaf 1,303, fnleaf 1,143, two_index_one_loop 1,844 | 0 |
| `lint_mutate`, all classes, at most 12 a class | names 107, ptrleaf 95 | 0 |

A first run showed 39 for held_guarded. They were my script's fault (its strip broke the guard's parentheses); with the script corrected: 366 mutants, 0.
Read as code: `_first_range_of_row` (used by `lint_offset_loops`), `index_groups`, `lint_copy_source_rows`, `lint_body_index_rows`, `lint_fn_cells`. None takes a values row as evidence for another line. `_owned_acc_row` I did not read beyond its call of `slot_form`.

## Right texts that are clean [R]
Two arrays under one index; two indexes in one loop; `owns(ga)` and `owns(gb)` under two guards with `ga[i].t = z`; `v[i] = v[0]` with a step of 2; nested structures `v[i].t.m`, `v[i].w.u.m`; leaves of type `bool`, `char`, `short`, enumeration, `unsigned long long`, pointer and function pointer; a member array and a matrix beside; a `static` local array; an index that is a parameter (assigned or not), `unsigned char`, `size_t`, `long`; an inner loop from 0; `switch`; ranges held through parameters.

## Not run, not finished
- Token mutants of `guard_range_two` and the other-line mutants of `held_guarded`: stopped by my time limit.
- The 35 ghost texts found in the directories of the orchestrator and other agents: the lint ran 160 s over them, smallest first, and was stopped; it printed no refusal, and how many it had read is not known.
- `leaves2`, `leaves`, `free_in_loop` and `malloc_beside` were not accepted by the tool in C++20 (my C text); `strleaf`, `const_table_helper` and `cxx` were refused by the tool: no text. `free_in_loop` and `malloc_beside` get no ghost in C23.
- The whole lint suites, the whole corpus, Silicon: not run. No program verdict was measured, and no wrong program that verifies was looked for (Audit 1's subject).
