# Auditor (Opus), S20 session 2, report 1: re-read of the change of question 2266 (e1 against the base)

**Verdict: PASS. No blocking item, no should-fix; four notes.** Lines are `$S/e1-wt/src/vir/lower.cpp` (equal to the worktree's file when read). [R] read or run here, [I] inferred.

## The questions
1. **A right program into exit 3, or a verdict lost: none found.** A loop that gets no pair has the base's text. In 38 probe functions (30 C, in C23 and C++20; 6 C++; 2 of the range form) the text without its `li_` lines equals the base's, line for line [R]. The only fact lost against the audited patch is `0 <= i` from a written 0, which the base never gave.
2. **Pair and ghost apart: no.** `loop_starts_at_zero` answers by (loop, variable), so all leaves with one index agree; declaration, `li <= i`, element line and assignment all hang on the one non-null result (32639, 32687-32760) [R].
3. **A nested loop that misses an enclosing `li <= i`: no.** Those lines are written before the loop's own pairs and do not ask for the start (32699). The dangerous case would be an inner loop without its pair inside an outer loop that has one for the same `i`: the outer element line would then fail at its back edge, exit 3. It cannot arise: a drop needs `i = 0` in the statement list that holds the inner loop; that list is inside the outer loop, so the outer walk finds an assignment that is no `i + c` and gives no pair [R code]. This rests on a loop standing in one list only; check.cpp 10915 refuses a repeated loop id [R], and the encoder gives every `for` a fresh one [R].
4. **Crash or misread: none found.** A null `var` is refused by check.cpp (Decl, Assign); null children are skipped; a loop not found in any list keeps its pair. [R by emitted text]
   - No pair: `for (int i = 0;`, `for (i = 0;`, `int i = 0, j = 7`, `i = 0, j = 7`, `size_t`, `unsigned char`, `0x0`, `(int)0u`, an enumerator 0, `i{}`, `i{0}`, `i(0)`, `std::size_t{0}`, a parameter set to 0, `do`, loops in `else` and in a `case`.
   - Pair kept: a label or a `case` between, `(i = 1)` inside an expression, an assignment in an `if`, `int i;` set in both branches, a second loop where the first stopped, an outer loop that does not reset `i`, `j` from 1 beside `i` from 0.
   - A label or `case` hidden in a nested block cannot be a second way in: such a `goto` is refused (seen), such a `case` too (encode.cpp, `stmk_switch_case`).

## Notes (cost: time only)
1. Kept although the start is 0: `i = j = 0` (both variables), `constexpr int z = 0; int i = z;`, `1 - 1`, `-0`, `false`, and `int i = 0; if (c) while ..` or `int i = 0; for (j = 0; ..)` with `i` as the index (the start stands in an enclosing list). A user will meet the last two and `i = j = 0`; all are as the record says.
2. Record 0085 says "the literal 0"; the code takes any constant whose value is 0 behind exact conversions (an enumerator, a cast). Harmless; one word in the record would settle it.
3. A pair dropped wrongly: no form found.
4. Emission time, 150 loops with eight leaves each: 1.21 s against 1.13 s on the base, one run each.

## Invariants
No `inhale`, `assume`, axiom or bodyless method in the diff [R]. Tests: `loop_below_inner_from_zero` and `loop_below_zero_not_written` (must verify), `loop_below_inner_writes_below` and `loop_below_from_zero` (must fail). The self-test's text checks pass: 6246 cases, 2012 rejections, 0 problems [R]; those cases were not run through Silicon here.

## Runs (one at a time, `memrun`)
| program | e1 | base |
|---|---|---|
| `auditor-1/right.c` C23: outer pair with an inner loop from 0 that moves the outer index; reset index; inner store at the outer index; `goto` past `i = 0` | verified, 44 s | two false `check` errors, 50 s |
| `auditor-1/wrong.c` C23: its twin, two elements really written | `check` at 24 and 75, both right | not run (no wrong program verified) |
| `auditor-1/last.c` C++20: the same nest over `owns(ga)` in a helper | verified, 7 s | false `check`, 5 s |

Not done: the corpus regeneration, `run_tests.py`, the lint, the time gain that question 2266 claims. No process of mine is left.
