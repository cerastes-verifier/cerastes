# Audit QL, report: the lint of Part B (snapshot `refs/tmp/s19-s2-l1` against HEAD `1965ce83ee`), Opus

A = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s2/audit-ql. Line numbers are the snapshot's.

## Verdict
- **The tool (question 5): your reading is confirmed.** No wrong program verified in 11 tries through `frozen/b5`. Nothing here holds Commit 2.
- **The lint's commit: hold it for two findings.** B1 loses a rule that HEAD has for an old position. B2 leaves the guard, which is all that is new in these positions, uncompared between a claim and its rows. In both, an edited text of a wrong program passes the new lint and verifies in Silicon, and HEAD's lint refuses it.
- No wrong program verifies through the tool, so there is no "does the base verify it too" to answer. The texts below are hand edits of emitted Viper.

## Blocking for the lint's commit
**B1. A framing row of one `ensures` now stands in for the missing row of another (old position).** `scripts/lint_viper.py:25861`, `pf_unguarded_prior` (25663).
The loop takes any row with the same trigger. A row without the guard is now accepted for a guarded clause, so an earlier clause's row satisfies a later one.
Program `A/p/e3_old_two.c`, both clauses in old positions: `ENSURES(r, forall(taut, a, n))`, then `ENSURES(r, !r || forall(past, a, n))`, where `past` reads `a[n]`.
- As emitted: both lints clean; the tool reports `permission` at line 7.
- Row 61 (the second clause's framing row) replaced by `assert true`: HEAD refuses, **the new lint accepts, Silicon verifies** (`e3_old_two_drop61.vpr`).
- Fix: tie a row without the guard to its own clause (rows taken in clause order, each used once; or compare the row's path with the clause's).

**B2. A claim's guard is never compared with the guard of its rows.** `quantifier_chain` (19517) and `LeafRows._check_problems` (22313) with the loop rules beside it.
Record 0086 item 8 says every row of an element read stands under the guard of its position. Nothing checks it, so the likeliest fault of this lowering, two arms swapped, passes. Rows moved from `!g` to `g`, the claim left under `!g`, in programs where the array has values only if `g`:

| Edited text (A/p) | Tool on the program | HEAD's lint | New lint | Silicon |
|---|---|---|---|---|
| `m1_swapped.vpr` (member, `check`) | `uninitialized` | refuses | accepts | verifies |
| `m2_swapped.vpr` (member, loop) | `uninitialized` | refuses | accepts | verifies |
| `m3_swapped.vpr` (plain `int`, loop) | `uninitialized` | refuses | accepts | verifies |
| `m3_dropped.vpr` (the same, all 8 rows gone) | `uninitialized` | refuses | accepts | verifies |

How much is older: HEAD refuses these because it refuses the position. In old positions it has the same gap: it accepts an unguarded member claim in a loop whose rows stand under `g`, and for plain elements it asks for no flag or bound row at all (dropped in `forall_check_local` and `forall_invariant_outside_array`: both lints accept).
- I call the **member** case blocking, because `LeafRows` already holds both sides there.
- The **plain element** case is a should-fix of its own: it is a new rule, for old positions too.
- Fix: the conjuncts before a flag or bound row's quantifier, less the loop's earlier clauses, must be among the conditions of the claim's chain (`_condition_atoms` gives them).

## Should fix
1. **The guard's own flag row is not asked for.** `_guard_reads_covered` (19649) asks only for `perm(..) > none`, which Silicon asks anyway. The row that only the text carries is `d_int`. `s2_guard_uninit.c` (`*p > 0 || forall`, `*p` without a value): row 68 dropped, HEAD refuses, the new lint accepts, Silicon verifies.
2. **A guard that is false without being the literal `false`.** `_chain_condition_ok` (19507) accepts `(g && (!g))`, `(!true)`, `(false || false)`, and two nested arms that contradict each other. `s1_false.vpr` verifies a false claim. **HEAD accepts it too**, so it is older.
3. **Over-refusals of the tool's own text:**
   - `e4_left_only.c`, a right program that verifies: `forall || !r` in a `pure` `ensures` whose `requires` has **two** value conjuncts (`0 <= n && n < 1000`). They print as one wrapped conjunct, which `pf_unguarded_prior` does not take apart.
   - Question 5's form: 7 of the 8 probes I linted are refused (6 problems each); the eighth has the quantifier on the left. The record and Commit 2 settle the form, so `memory_free_pfs` (19667) should give every `pf_` function, and the end of `test_the_reach_of_a_marked_row` changes with it.
4. **Unit tests that do not hold their rule.** I took out 17 rules one at a time and ran `QuantifierPositionTests`: 6 were noticed, 11 were not.
   - `test_the_framing_row_of_a_left_operand..` (test_lint_viper.py:52609): its first edit has unbalanced parentheses (75 against 74), so it is refused for that. With `pf_unguarded_prior` always true the class still passes. The rule itself works: the balanced edit is refused.
   - The tightening at 21164 (a prior may not name the bare body of a guarded claim) is right: HEAD accepts that text, the new lint refuses it. No test of the class holds it, because `inv_arms` has a conditional and no `==>`.
   - Also unnoticed: earlier `ensures` only; only a guard that starts `(!`; `_has_marked_row_beside`; the counts of `_membership_reads`; a call that writes a named local; a `wildcard` in a chain's leaf; the flag row against the marked row; the chain's leaves in `_leaf_quants`. The eleventh, the `<==>` test, looks redundant.
   - I ran only this class, so an older test may hold some of them.

## Notes
1. `_check_problems` (22338) compares a flag row with and without its guard. With the guard only, 198 kept files that hold a member's marked row give no new problem. Today `(1 == 2) ==> (forall ..d_int)` passes beside marked rows without a guard; HEAD accepts it too.
2. Your list, items 3, 6 and 7: nothing dangerous found.
   - 3: a narrowed precondition row of an application is accepted (`n2_narrow118.vpr`), but Silicon refuses the program, because the claim prints `G ? pf : false`.
   - 6: by reading, the in-block test equals the interval test wherever the function's precondition holds, and Silicon asks for that.
   - 7: by reading, an `assert` adds no fact, and the call checks its own `requires`.
3. Positions: `!`, left of `==>`, a condition, `==`, `!=`, `<==>`, `||`, `let` and `unfolding` before the quantifier are refused by the chain. It lets `[A, B]`, `exists` and `forperm` through beside a quantifier, but older rules of the lint refuse each (tried).
4. Order: a line that names a claim stated only after it is refused. A claim moved before its own bound and flag lines in an invariant is accepted; I did not find a way to use it.
5. Mutant classes: with the position rule made permissive, `fq-pos-eq` and `fq-pos-ne` fail (31 mutants each). The other five are still refused, by other rules, so they do not test the marking itself.

## Question 5: the probes (c23, `frozen/b5`, A/p/q*.c), guard `readsp(p) || forall(..)` unless said
All refused by the tool: array not held; `p` freed (with the array held, and not held); array without values; array without values only where `*p == 1`, under `!readsp(p) || ..`; an arm of `?:`; quantifier on the left; array dead (block scope); guard and quantifier on the same unheld array; array half held; the function's `requires` not met. The right twin (`*p > 0` required, the array not held) verifies, as it should.

## What ran and what did not
- Reproduced: the 12 fixtures are clean under the new lint and refused by HEAD's; `QuantifierPositionTests` and the position-class test pass on the snapshot.
- Not run: the full lint suites, the author's 19,893-file corpus run, c++20 for the probes, Part C's Viper.
- Not measured: `n1_two_apps.c` (no Silicon verdict in 150 s). Its text is refused by both lints (9 problems); I did not look into why.
- Repeat with `A/run1.sh <name>` (tool), `A/sil.sh <file>` (Silicon on a text), `A/t*.py` (both lints), `A/mut.py` and `A/mut2.py` (rules taken out). Nothing of mine is left running; nothing in the repository was written outside A. One command of mine held a `cd` (to `/dev/null`); it failed and changed nothing.
