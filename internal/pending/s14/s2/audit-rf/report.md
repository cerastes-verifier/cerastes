VERDICT (first part, f2; the repair f3 is read in "Second part" below, which closes findings 1 to 3): no blocking finding. The new spelling of a guarded conjunct is equivalent to the guard, and no wrong program verified. But the class of Audit F's finding 1 is NOT closed: a division, remainder or shift by a LITERAL behind a ghost guard is accepted by the reader and ends in the backstop's internal error, exit 3 (correct programs, fail closed). 3 should fix, 3 notes.

# Re-read RF (Opus): f2 = 857d0e59a9 against 6db6bb40ee, `src include`
Read in S/f2-wt (HEAD checked), run with S/frozen/f2 (sha256 as in its README). S = W/build/s14/s2, A = S/audit-rf. [R] = run or read by me; [I] = inferred.

## Blocking
None.

## Should fix (all fail closed)
1. **Exit 3 on a correct program: `/`, `%`, `<<`, `>>` with a literal operand, behind a ghost guard.** [R] `src/vir/lower.cpp:23115` (`buries_ghost` in `wand_of`), cause in `keeps_side` (22963).
   `CERASTES_KEEPS(nodes_count(n) <= INT_MAX - i, cerastes_whole(nodes_count(n)) == i + nodes_count(n) && (i == 0 || nodes_count(n) / 2 >= 0))` (A/fix/k_half.c): "internal inconsistency ... a term of ghosts that is not one ghost", exit 3. Without `i == 0 ||` it verifies (k_half_plain.c).
   Cause: these operators have an obligation on one operand alone; for a literal it is a closed term (`2 != 0`, `0 <= 1 && 1 < 32`, `1 >= 0`), and behind a ghost it becomes `e2 || (2 != 0)`: ghosts without a getter. The reader accepts a literal on purpose (question 1424: "A constant divisor ... verif[ies]").
   Also: `1 << (g % 3)`, `g >> 1`, `g / BLUE`, `(short)(g % 7)`, `(i != 0 && g % 2 == 1) || true`, `i == 0 ? g : k` over `i == 0 ? 2 : g % 5 + 1` (A/rd2.txt). Not hit: a guard that holds only getters; a ghost further out than a getter (`i == 0 || (g == 0 || g % 2 >= 0)`), since the term under the ghost then holds a getter.
   Not a regression: f1 ends in exit 3 too (Silicon's "Quantified arguments can only be used directly"; c_guarded0, c_guardedenum, k_half). It contradicts il-analyst-l-c's "No class is left that the lowering cannot write" and question 1424's "end in no exit 3 any more": their operator probes were unguarded and their guard probes had no literal operand.
   Extent: random clauses with these forms: 37 of 60 files (6 functions each) hit it; the same generator without them: 0 of 100. By reading, these are the only obligations that can lose the getter (all `obl` calls of `binary`, `unary`, `convert`, `seq_node`).
   Fix: in `keeps_side`, leave out an obligation whose condition is closed (no variable, no application) and evaluates to true; nothing else may be left out. Checked by hand on f1's Viper of k_half with those terms replaced by `true`: Silicon verifies it (A/fix/k_half_stripped.vpr, stripped.out). A literal that makes it false (`i == 0 || g / 0 >= 0`, c_gzero: internal error today) needs a refusal in the reader (`/ 0`, `% 0`, a count outside the width).
   Tests: k_half.c as must-verify; the 0 divisor as a rejection.
2. **A plain literal divisor is refused when C converts it.** [R] `src/backend/encode.cpp:41858` (`one_sided` asks for `Kind::Const`; the converted literal is a `Convert` over one). `cerastes_seq_len(node_values(n)) / 2`, `... % 2`, and a `long` getter `/ 2` or `% 2` are `unsupported_annotation`, "an expression without one that is no constant"; with `2UL` or `2L` they are accepted (A/rd3.txt). Also refused: `/ (1 + 1)`, `/ -2`, `/ +2`, `/ (short)2`, `/ (true ? 2 : k)`.
   Record item 11 says "no literal (a constant after folding)" and question 1424 that a constant divisor verifies: neither holds here. edg-backend-b's report names only the written casts and `-2`; the implicit conversion is the common form. Fix: treat a getter-free part that is closed as a literal (its value folded), or say it in the record, the page and the message.
3. **No committed must-fail test for a guarded obligation (invariant 2).** [R by listing the clauses of tests/memory/negative; not run as a mutant] `pred_walk_clause_negated_guards_post.c` fails at its `ensures`, not at the obligation; the four new self-test cases are must-verify texts. A `guarded_conjunct` that lost the obligation would, by reading, pass them. Ready: A/s/t_oo_bad.c, t_aa_bad.c (`invariant-entry`), w_oo_bad.c (`invariant-preserved` + `fold`), each with its `_ok` twin.

## Notes
4. `s14f_guard_defined_under_ghost` has no text assertion, and cannot fail on the order in Silicon: `c_div` is total (0 for a divisor 0). It pins only that the form lowers. Add a `pb_has` on the order.
5. The backstop message ("reached lowering") gives the user no way out; while finding 1 stands, a refusal in the reader would be better than exit 3.
6. No inhale, assume or axiom is added by the diff. [R]

## The four questions
1. **Equivalence: holds.** By reading: `guard ==> cond` with guard `p1 && .. && pn` becomes `p1 op (p2 op (.. cond))`, with `!g ==> x` written `g || x`; the split is of `&&` only, order kept, nothing dropped. [R] A/check.py parses each emitted wand and compares both sides with an independent C evaluator (value and undefined behaviour) on random values:
   738 functions, 1,476 sides, 590,400 evaluations, 0 differences; the give-back's `pg_` row is the wand's left side term for term in all 738; every wand text of one function is one shape. Control: with `g || (` turned into `g ==> (` in 12 files it reports 5,050 differences.
   In Silicon, 24 programs (A/s, s20.txt; one, two and three guards, `&&`, `||`, `?:`, `!`, a getter between; 16 on the right side, 8 on the left with a `break`): the 12 whose overflow is excluded by the guard verify, the 12 whose overflow lies where the guard holds fail, at `invariant-entry` (right) or `invariant-preserved` (left; w_c, w_oo and w_ogo also at the `fold` row, w_aa not).
2. **Order: right.** Each obligation comes before what uses it, under a prefix of its guard. No evaluation met a division by zero or a negative shift count before its row. The prelude functions are total anyway, so the order cannot make a term undefined; `pgw_` stands behind its `acc`.
3. **Question 1424's refusal lets none of the seven through.** 26 probes (A/rd.txt, rd2.txt) of a ghost operand or a disguised constant (nested conversion, `?:`, parentheses, `k - k + 2`, `(int)(k > 0)`, left operands, under `-`, `!`, a nested division, `cerastes_whole`, a ghost sequence with a getter's count): refused when no getter is in the operand. `g / (k + 0 * g)` is accepted, rightly: the obligation then holds a getter.
4. **Yes, the backstop fires on correct programs:** finding 1. No other cause found.

## Not covered
- Two random accepted clauses (z0_0, z3_1) ran into the 300 s limit in Silicon: no verdict. The other random and probe runs ended in ordinary results, none in "Quantified arguments".
- Not rerun: the self-test counts, the lint, il-analyst-l-c's 51 and edg-backend-b's 57 probes (k1.c is accepted by f2's reader and lowering: reproduced through the hook only).
- 600 of the 738 functions are from the generator without literal operands; 138 from the one with them.

# Second part: the repair, f3 = 6b8accc88f against 857d0e59a9 (`src include`), 16:19Z to 16:30Z
VERDICT: the repair holds. No blocking finding: no row that is false is left out, no folded constant has a wrong value or lost a row, and findings 1 to 3 of the first part are closed. 1 should fix (three new refusals without a test), 3 notes.
Run with S/frozen/f3 (sha256 as in its README). [R] = run or read by me; [I] = inferred.

## Should fix
7. **Three of the four new refusals have no test.** [R: no clause of f3's tests/memory has one] `keeps_false_constant` (encode.cpp): a constant shift count outside the width, a negative constant shifted left, a negative constant index. Only the zero divisor is pinned (`pred_walk_reject_keeps_zero_divisor.c`).
   If one of them were lost, the result is still fail closed: the first two end in the lowering's internal error, the index's row holds the getter and fails. Ready: A/ob/bad_shr32.c, bad_shlneg.c, A/sq/s_atneg.c.

## 1. The evaluator (`closed_truth`): takes nothing for true that is not
- By reading [R]: it knows `BoolLit`; decimal literals (also under one unary minus) under `== != < <= > >=`, compared exactly as text of any size; `!`, `&&`, `||` with both sides known. Every other node (arithmetic, a function, `==>`, `?:`, a malformed literal such as `-0`) gives none, and `keeps_side` drops a row only for a definite `true`; else `internal_error`.
- It does no typed arithmetic, so width and signedness cannot go wrong in it: they are in the row's own bounds (`!(c < 0 || width-1 < c)`), which this diff does not change.
- Which rows can be closed [R, all `obl` calls of `binary`, `unary`, `convert`, `seq_node`]: `b != 0`, the shift count's range, `<<`'s `a >= 0`, each with a constant operand. The `MIN / -1` row, the result of `<<`, and the rows of an index, `take`, `drop`, a conversion and a negation always hold the getter, so they are never dropped.
- In Silicon, rows that must stay, behind a guard that holds at entry (A/ob/row_*.c, sq): `(-INT_MAX - 1) / (g - 1)`, the same with `%`, `(-g - 1) / -1`, `(short)g`, `g << 1`, `2 << (g % 31)`, `take(s, -1)`, `at(s, 5)`: all 8 fail.
- check.py on f3 (both sides of the wand against the C evaluator, where a zero divisor or a bad count counts as undefined): 0 differences on 360 + 600 functions, 768,000 evaluations.

## 2. The fold in the reader (`keeps_constant`): right values, no row lost
- By reading [R]: a node is folded only if its operands are integer constants of at most 64 bits and the exact value lies in the node's own type. For a conversion, a unary minus and `+ - *` that is exactly when the row it owes holds. Host overflow (`__int128`) leaves it unfolded. Results of `bool`, enumeration, callback and 128-bit type are not folded. The flag is set only while a clause is read and cleared before every return.
- Random constant expressions (A/constgen.py; literals of 6 types, enumerators, `sizeof`, casts to 11 types, 14 operators), the emitted literal against an exact typed evaluator that gcc confirms (0 of 2,139 differ): 3,408 in C23 and 900 again in C++20. 1,976 were literals in the wand, **0 with a wrong value or a step out of range**; the rest stay ghosts with their own rows. Every exact expression of the folded forms was folded.
- Named cases: `UINT_MAX + 1u`, `UINT_MAX + 2u`, `(unsigned char)256`, `(int)(0u - 1u)` are not folded, and refused as an operand. `INT_MIN` by `-INT_MAX - 1` is folded and its `/ -1` row stays.

## 3. The first part's programs on f3
- The 60 files (37 failed before): 60 accepted; the 100: 100 accepted. My reader probes: no exit 3. The 8 smallest formerly failing clauses in Silicon: ordinary errors (exit 1; the clauses are random and false), none "Quantified arguments".
- k_half verifies (18 s), and 15 more correct programs with a constant operand behind a guard (A/ob/ok_*.c, ob3.txt). `i == 0 || g / 0 >= 0` is refused at the clause, as are 8 other spellings of a zero divisor (`% 0` among them).
- The 24 guard programs have f2's Viper byte for byte, so their verdicts stand. Finding 2's forms (`seq_len / 2`, `% 2`, a `long` getter `/ 2`, `(1 + 1)`, `-2`) are accepted. Finding 3's must-fail tests are in (`pred_walk_clause_guarded_{or,and,when}_overflow.c`).

## Notes
8. `take` and `drop` by a negative constant are accepted and fail at their row, while a negative index is refused. Fails closed; one sentence in the record would do.
9. A statement item in `full.obls` has a null condition, and `closed_truth` would read through it. By reading, no form that the clause accepts makes one (they belong to memory, calls and pointer branches). A null check that gives none would make it an internal error instead of a crash.
10. The three existing tests edited in this range only gained a `(void)x;`; no `expect:` line changed. No inhale, assume or axiom is added.

## Not covered
The lint changes (`scripts/`), the self-test counts and the new committed tests were not run by me. Of the 37 files, 8 clauses ran in Silicon; the others only through the reader, the lowering and check.py.
