# Counsel report 1: checkpoint before Commit R (M4.5e1f session 1)

**Proceed after the changes.** All are text; none changes a rule and none needs a run or a second read. Nothing found is unsound. Findings 1 to 4 before the commit; finding 5 is for session 2 and goes to the owner.

R = internal/decisions/0081-least-share-over-a-range.md. Four questions answered; one matter sent back (finding 5).

## What must change

1. **Should fix (a false fact, R, Tables, T-U).** The 1,051 and 710 files are not self-test files. A read-only count of mine: `base/st` has only 268 files with a first-slot row, so 1,051 files cannot have received a statement there; `base/vpr` has 1,273. `unleast_test.py` and `unorderd_test.py` default to `S/base/vpr`, and 710 agrees with the plan's "about 720" emitted programs. Replace
   "written by script into the frozen base's self-test files:" by
   "written by script into the frozen base's 17,226 emitted programs:".

2. **Should fix (R contradicts itself, Tables, T-L against item 7 (2)).** T-L's bullet says "requires the binding on the next line"; item 7 (2) lets a sibling leaf's or field's statements stand between, and t-l.md 2.3 (lines 111-113) accepts a group. Replace by
   "requires the binding on the line after the group (one or more statements on consecutive lines: the leaves and fields of one amount)".

3. **Should fix (R item 1 (b)).** "T-C and T-P restate it for items 5 and 6 before their code": T-C is done and says nothing of it. T-A section 8 does cover it ("every VIR statement is lowered once"). Replace the parenthesis by
   "(T-A section 8, for every statement of a body; checked again for items 5 and 6 before their code)".

4. **Should fix (two pointers say more than 0081).** Item 3 keeps the first slot in a kept-walk step and for a base tied to a read-only block; item 2 excludes dispatchers. The limit stays there.
   - 0060 item 6: after "the listed limit is gone at calls for a keeping call" insert "(except where 0081 items 2 and 3 keep the first slot: a dispatcher, a kept-walk step, a base tied to a read-only block)".
   - 0064 item 7: replace ", and the limit is gone." by "; the limit stays where 0081 items 2 and 3 keep the first slot."

5. **To the owner, before session 2's loop code; does not block Commit R or Part A.** `tests/memory/negative/main_args_callee_consumes.c` (`permission @ L25`) would flip under item 6, and no flip list names it (plan section 2: F1 to F7, the self-test cases, the "until session 2" pins).
   - Why: `take(argv, argc)` keeps an equal part of every slot. The only failing rows are the loop's entry rows at `amt_0` (base Viper lines 117-118, place `p_argv__1`). With `kr_<place>` = the least they hold, the body only reads, and `main` promises nothing back: it should verify. By reading, not run.
   - Soundness: none at risk (the program is correct; today's error is a false alarm). The `expect:` line is still the owner's word.
   - Fail-closed default: `main`'s synthetic argv range keeps `amt_0`, so the test stands. Fixing session: session 2, T-P.
   - Add at the end of R's T-K bullet: "**For T-P:** `main_args_callee_consumes.c` (`main`'s argv range, a loop after a keeping call) would verify under item 6 and is in no flip list: a question to the owner before session 2's loop code."

6. **Note (R, T-A's self-test bullet).** "in 87 the failing row is one that moves" is loose: t-a.md groups B and E fail at a shape or separation row whose index shifts. And it was argued from text, not run (t-a.md, header). Suggested: "in 87 an expected error stands among the rows that order D reorders, and by reading only its index, … never the category or the C line; Part D's self-test run is the check."

7. **Note (0060 item 8's pointer).** "order D is built" is true only from Commit 2; and "an argument the caller holds nothing of [is] one error" is not said in 0081 item 4 (it follows from it for a count above 0). Suggested: "order D is adopted (code: M4.5e1f, Commit 2)", and in 0081 item 4 after "the leaf's": ", and so does an argument the caller holds nothing of (a count above 0)". 0063 item 13's pointer likewise reads as built, and Part C may move to session 2.

8. **Note.** No `Co-Authored-By: Claude` trailer on the commit (CLAUDE.md, Conventions).

## The questions

1. **Advisor's changes: all in, meaning intact.** 1a to 1f, 2, 3a, 3b, 4a, 5 and 6 found in R. 3a's fallback is rightly replaced by the row that passed (t-s.md, `element_array`); 1e rightly drops "no T-S shape ran there" (row `predicate`). Contradictions inside R: findings 2 and 3 only. Against the plan's sections 2 and 3: none beyond the advisor's text changes and T-L's stricter ruling on moved `var` lines.
2. **Pointers:** 0061, 0063, 0065, 0067 and 0060 items 11 and 16 say what 0081 says. Exceptions: findings 4 and 7.
3. **Numbers:** T-A 34, 4, 7, 354, 87 match t-a.md sections 5 and 6. T-K 233, 17,226, 132 (69), 28 (16), and one test for guarded pairs match keepers.txt. T-U 4,816, 1,051, 1,525, 710, none refused match the logs; only the tree's name is wrong (finding 1).
4. **The 13 tests: none flips in Part A** (settled by reading; the Silicon set decides).
   - `const_array_lend_*` (2): base tied to `K`, first slot kept, text unchanged.
   - `heldgroup_lend_control_*` (2), `heldgroup_loop_consume`, `main_args_loop_literal_callee_consumes`: the error is what the caller cannot give back, at the return or the back edge; a different positive amount changes nothing.
   - `main_args_callee_consumes`: the loop's entry rows are untouched in session 1 (session 2: finding 5).
   - `main_args_free_after_read_share`: one slot, so the least is slot 0's; still `invalid-free`.
   - `pure_keep_fact_owns_alias`: `overflow` in the callee's contract, no amount in it; `c != 0` with `n > 0` is contradictory there (a read share beside full ownership).
   - `null_c_reads_range`, `null_cpp_reads_range`, `atoms_empty_range_wrong`: fail at the shape row, before the amount.
   - `atoms_empty_range` (verified): count 0, guard false; the statement is true.
   - The superset looks complete: in the other 53 tests' marked methods (C++ mode) no binding takes a range's first slot for a call; the ranges lent there are literals.

**The alternative** (commit as it stands): no soundness cost, but the record wins over the plan once filed, and the T-L sentence would tell the fresh lint-owner to refuse the second field's statement.

## Checked
R and the six diffs in full; the plan's sections 2 to 4; advisor-report-1; t-a, t-k-predicate, t-s, t-c; t-l in part; keepers.py and keepers.txt; the T-U tests and logs; all 13 tests; the base Viper of `main_args_callee_consumes` (c23). The diff touches six records and adds one file: no `expect:` line, no golden, no code. I ran no build, test or verifier; two read-only text counts over `S/base`.
**Unverified:** source line numbers in R (the advisor's check); T-S's and T-C's raw Silicon outputs; T-S's sub-bullets on one keep and on function pointers; item 6 beyond finding 5.

## Needs
None for Commit R. For finding 5: at T-P, one Silicon run of `main_args_callee_consumes` with the snapshot set in.
