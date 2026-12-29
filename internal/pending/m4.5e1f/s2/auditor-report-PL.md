# Audit PL (Opus), M4.5e1f session 2: the lint's form for loops

Snapshot refs/tmp/e1f-s2-l1 (99d743122f) against refs/tmp/e1f-s2-p3; oracle: the scripts of c38199f8dc (with its internal/decisions), copied to S/auditor-pl/base. LV = S/l1-wt/scripts/lint_viper.py. 2026-12-29, 00:11 to 00:44 New York. Scripts, logs and accepted plants: S/auditor-pl/ (`plants/`).

## Verdict

**The lint can be committed. No blocking issue.** I found no text with an `inhale` or `assume` that it accepts and that is not record 0081 item 1's exact statement, and no accepted plant that cuts a path. On every plant the new lint accepts, the base lint accepts the same change on the base text, so the view hides no fault that the older rules would have caught. One should-fix: the loop form lost a check that the call form has. All that it lets through fails closed.

## BLOCKING

None.

## SHOULD-FIX

**S1. Between a loop's snapshot and its rows the lint admits what makes the rows a different range or a different state.** `_least_entry` (LV 35654) and its callers `_least_loop_rows` (35729) and `_least_part` (35788).
- An assignment to a name the statements read. The rows still match as text, but they mean another range. Plants: `t__1 := t__2`, or `t__1 := null`, right behind `assert none < kr_1__0` in loop_parts; `t__4 := t__1` behind the binding in loop_heap. New lint: accepted. Base lint on the base text: clean. The call form refuses the same plant (`s.reads & assigned`, LV 35521): shown on the `take` call of loop_main.
- A call. `t__0 := f_keep_slot__0(..)` matches the assignment pattern. Accepted: the whole keeping call moved between the snapshot and the entry rows (loop_guarded), the whole lend of `take` there (loop_main), a call between `label lh_0` and the `while`. The snapshot is then of a state before the keep: question 238's false alarm again.
- Any label (LV 35666), where record item 7 (5b) and the owner's report speak of `label lh_<loop>`. With it, a forward `goto l_x` over the statements and the binding is accepted; on that path `kr` has no value.
- Why it does not block: `kr` stays one `Perm` local with one assignment, and Viper checks the entry rows, the conjuncts and the back-edge rows at whatever value it has. By reading; not run through Silicon.
- Fix: from the first `kb__` or statement line to the `while`, refuse a call, a label other than `lh_<loop>`, and an assignment to a name in the statements or in a `kb__` value. Over the 169 loop bindings of p3's outputs and the fixtures there is no such line, so nothing real would be refused. Add one twin for each to `LoopLeastTests`.

## NOTES

1. **The lint raises instead of reporting** when the `none` row's guard is an unparenthesized mix (`true || false && true`, `a && b ? c : d`): `_least_guard_conjuncts` (LV 35597) calls `_flatten_and` outside the `try` of `_same_conjuncts`. A traceback is still red, but it names no line. The lowering parenthesizes every guard, so nothing emits this.
2. **`var kr_0__0: Perm` (or `kb__0`) declared inside the loop's body, or behind the loop, is accepted**, and the view blanks the line (LV 35932). Silicon refuses the first ("undeclared identifier `kr_0__0`", 7 errors, 1.6 s; my only prover run). The others not run.
3. **Accepted beside a correct set of rows:** a further back-edge row of the same leaf at `amt_0` or at `write` (LV 35753 skips a row with no `kr`); a back-edge row as the first line of the body; the sibling's addend left out of an entry or back-edge row. The base accepts each on the base text. More demanding rows, or a later failure in the invariant.
4. **Heap part:** also accepted are a statement and entry row over 3 or 5 slots where the conjuncts have 4, the entry rows under `if (false)` or a negated guard, and dropped conjuncts or back-edge rows. The base is the same. The owner's 18 survivors are single-token changes; these are more of the same kind.
5. **Older gap, not this diff's:** a stray `goto l_end` before the loop's entry (loop_guarded line 110, loop_main line 129) is clean under both lints, and makes the rest of the body dead.

## The questions

1. **No.** An accepted `inhale` is still rebuilt from its parts and compared (that code is unchanged), its number is one statement's, and a statement in the body of the loop whose rows name it is refused. In all 1,532 accepted fuzz plants every `inhale` of the file is an accepted statement. The token table is byte for byte the base's.
2. Refused, each tried: `kr` assigned in the body in 13 spellings (call target, second target, tab, comment, two lines, inside braces, with a declaration); assigned twice; the binding or the whole group in the body; exchanged snapshots in entry rows, conjuncts, back rows or bindings; an inner loop at the outer snapshot; the second of two loops at the first's; exchanged loop numbers; a row or conjunct missing or at another amount in place of `kr`; a `kb` that is not the row's term, is assigned twice or stands in an `if`; `kr` in a contract, a `while` condition, a `decreases`, an `old`; backward jumps; a heap part's binding on another base; the wrong sibling in the sum form. Accepted: S1 and notes 2 to 4.
3. **Nothing found.** 528 files with no loop form, with their maps: both lints give the same answers. 2,847 random plants on 11 of the 18 call and copy fixtures (I stopped the run there for time): none that the base refuses and the new lint takes.
4. **The owner's limits.** 1 is true (a place left at `amt_0` is accepted). 2 is true (`amt_1` for `amt_0`, and `kb` with its rows at a wrong term, are accepted). 3 is too broad: with a least of `none` the amount is `perm(first)`, so the entry row fails while the first slot is held; `range_loop_least_heap_gone.c` expects just that. It holds only where the first slot holds nothing either, as on the base. **A fourth of the same kind: the guard.** Negated, `true` or `false` in the binding and all rows at once is accepted, by the base as well. It fails closed. S1 is a gap that the lint can close, not a limit.

## What ran

| Check | Result |
|---|---|
| 118 files with a loop form (p3's test outputs and `looplst_*`), with maps: the new lint, and the base lint on my own inverse (statements out, `kr` read as the amount) | same verdict in all; only the 4 `range_loop_least_element*` files are refused, by both, 7 problems each; those two tests are gone from W and are not in l1 |
| that inverse against the lint's view | equal line by line, but for the statements of a call in the same method, which my inverse leaves alone |
| line plants: drop, double, move, swap, foreign lines; the 5 fixtures and `range_loop_least_return` | 7,756; 1,401 accepted, none refused by the base on the inverse |
| token plants, single and the same change in all rows; struct, offset, matrix, string, two parts, return | 7,972; 131 accepted, all in the flag, range and value conjuncts, the file's head comment, or one change made in every row; none refused by the base on the inverse |
| `LoopLeastTests` with `LeastStatementTests`; `LoopLeastClassTests` | 59 OK; 2 OK |

The fuzz ran without position maps, so it accepts slightly more than the real lint.

## Not checked

- The owner's battery (3,387 mutants, 18 clean), the three whole suites and the 87 gated self-test files as he counted them: not reproduced.
- A loop's snapshot inside a kept walk (LV 36166): no file has one; by reading only.
- check.sh's new `VIR_CASES_MIN` (6198): in the diff, not the lint's.
- Pairs of unrelated changes, beyond the plants by hand.
