# Audit L, re-read of the lint's fixes (l1..l2; W's four lint files have the sha256 of lint-owner report 3)

**Verdict: the code fixes PASS: B1, B2 and N1 are closed, and no corpus file is refused. ONE BLOCKING ITEM, words only: item 11's list still omits one kind of fault (F1).** Its sentence and carriers are below; it needs no change of the lint and no rerun.
`O` = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3/build/m4.5e3/s1/auditor-l2`. The record is `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3/internal/decisions/0082-quantifiers-over-structure-members.md`.

## Blocking
**F1. UNSOUND (net), record item 11, "What the lint cannot check": nothing names the site's arguments or the scalar part of `E`.** A lowering that maps a parameter to the wrong argument writes such text. Each plant changes the `ensures` and its return row; each lints clean and turns 1 error into verified (Silicon):
| fault | plant | existing carrier |
|---|---|---|
| a trailing argument's value (`3` -> `2`) | `O/plant/argument.vpr`, L50, L85 | `forall_ensures_three_wrong.c`, `postcondition @ L21` |
| an operator or constant of `E` (`a[i] < 3` -> `<= 3`) | `O/plant/operator.vpr`, L50, L85 | the same |
| the pointer argument: trigger, range and every read over another root, consistently | `O/plant/root2.vpr`, L77, L103 | `forall_unindexed_root_wrong.c`, `postcondition @ L24` |

The list has the root of a *binder-free* read only. Closes with, under *Of a read*: "that the site's arguments are the program's (a scalar's value; a pointer's root, where trigger, range and reads all name the same wrong one), and that the operators and constants of `E` are". The carriers are the table's; the "before" of the two existing tests is their `expect:`, not rerun.

## Should fix (words or one test; not blocking)
**F2. UNSOUND (net): a framing row that is there, but in another state.** B1's fix guards only the literal `false`. `O/c/q4.c` (`i = 0; i = 5;`, `b` owned for 2) reports `permission @ L12` in both modes. With its entry row moved above `i := 5` (`O/plant/moved_row.vpr`, c++20 text) the lint gives 0 and Silicon verifies.
I read "that it is there at all" as covering it in substance; say "and in its site's state". I found no existing test that carries the moved row (searched by reading, not by runs); `q4.c` would, as a must-fail test.
**F3. FAILS CLOSED, new with B2 (b): the lowering itself writes the `false` that the rule refuses.** An unframed `bool` read becomes its dummy `false`, so `p[k] ? x : y` and `p[k] == true` give `(false ? ..)`, and `return p[k];` gives `==> false` on `requires`, `ensures` and the loop's own clause.
`O/c/p4.c` (range empty) is correct and **verified** by the tool; l1 admits its Viper, l2 refuses L46 and L47. Also refused: `p1.c` L300, L301; `p5.c` L31, L43; `p6.c`; `p9.c` in both modes. No corpus file has the form, so it does not block.
The record's "A refusal of legal text" names only a `false` the *program* writes: add "or the dummy of an unframed `bool` read". A later must-fail test of that form would turn the lint stage red.

## Notes
- N1: `old(false)` counts as literal in a consequent and in a `?:` condition but not in an antecedent (`_false_conjunct`): admitted there on 14 of 18 `invariant` and 26 of 28 `assert` lines. "Another spelling" covers it.
- N2: the cover accepts any `lh_<n>` that no `goto` names, not only the loop's own label. Harmless: a label changes no state.
- N3: on the join with M4.5e1f, its blanked `inhale` lines read as blank in `direct`. Harmless by reading (the row is asserted before it, and no variable changes); not run.

## The briefing's questions
1. **Closed.** `t5_moved`, `t6_false`, `hit_false`: refused; all of `hand2.py`'s moves refused, its three harmless ones admitted. My 16 state faults on nested, consecutive and `goto` loops with a literal guard (`O/state2.py`): the 15 that change the cover are refused by the literal rule, among them another loop's rows, a row behind the inner `}`, an `if`, an `inhale`, a declaration, and a `goto` over the row; the one admitted is N2's label. The three `goto` and `continue` plants of `O/state.py` are refused too.
   A `false` in a read's membership, six forms (`c && false`, `false && c`, alone, `c && (x && false)`, a nested `?:`, C's `((false ? 1 : 0) != 0)`): 36 of 36 lines refused for each form.
2. **Corpora:** I reran the 1,412 files with a user quantifier in `S/k2/vpr` and `S/k2/st`: 0 refused. The cover is asked in 3 files, 2 lines each, and holds. In no file does a line another rule blanked stand between the rows and the `while`. Behind the framing rows the lowering writes only the label, or a kept walk's lines (`lower.cpp` 33439 to 33474); a kept walk with an unframed quantified invariant beside it is rejected (`O/c/k1.c`, `unsupported_statement`). A framed `bool` read and nested, `for`, `goto` and `continue` loops lint clean. Outside the corpora: F3.
3. **The list:** F1 and F2. The other faults I planted that lint clean are on it: arms swapped, `!c`, `c && (0 == 1)`, the read as its dummy or with no membership, a consequent `!true`, `(true && false)` or `!(0 == 0)`.

## Done and not done
- 14 Silicon or tool runs through `memrun`, one at a time; none left. `UserQuantifierTermTests` (24) and `FqClassTests` (5) rerun: OK.
- Not rerun, taken from the lint-owner: the full suites, the battery, the merged lint, the corpus files without a user quantifier. The text faults ran on samples of 21 and 22 files.
- `forall_old_kept_wrong.c`: read, not run. One command of mine held a `cd /`, against the rule; it had no effect. Nothing written outside `O` and this report; no commit.
