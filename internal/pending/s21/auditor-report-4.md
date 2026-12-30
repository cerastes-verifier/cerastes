# auditor, report 4 (S21 session 1): S/e4/joined.patch (g5a) and S/e4/e4-on-joined.patch (g5b)

VERDICT
- **joined.patch: PASS WITH SHOULD-FIX** (issues 1, 2, 3, 5).
- **e4-on-joined.patch: PASS WITH SHOULD-FIX** (issues 1, 4, 5). It cannot land before question 2304 is answered: g5b's
  self-test has 4 failing cases (`mb_beside_heap_lit`, `_lit_vacuity`, `_ro`, `_ro_vacuity`), which pin the plain text.
- No wrong program verified on g5a or g5b, so there is no base question of that kind. On the base every wrong program of
  mine ends in exit 3.

BLOCKING: none.

SHOULD FIX
1. **The second `permission` line is not stated, and encoding.md reads as if it could not happen.** encoding.md ("The joined
   rows"): "Where one row alone fails, Silicon ends the path there and the joined row adds no second error". That holds for
   one path. With two paths there are two lines at one loop: f01 on g5a and g5b, "abc" and "xyz". w8 on g5b has three lines at
   one brace. Neither text says so. Add the sentence to encoding.md, and to memory.adoc if a user should expect it.
2. **The joined row can blame a literal that no callee was given** (lower.cpp, `held_group_loop_rows`, `literal_text`: the
   last literal's text). Program S/auditor-III/p/r4_three_known_inside.c: a = b = "abc", c = "xyz", `if (a == b)`, a loop with
   `watchc(a)` in its body. Observed on g5a, C23 and C++20, the only line: "the loop needs the share of the string literal
   "xyz" that `main` holds, but a callee may have kept part of it". Expected: "abc", or a text that names all the joined
   objects. The line and the category are right. c2 and the base: exit 3 (report 3). A text for the whole row ("the shares
   of the string literals ... together") cures it; the two lines of issue 1 stay, and neither is then false.
3. **No self-test case joins a `const` object's row with a literal's.** The three new cases hold literals only. The shapes that
   use the other branch are r6 (`const char K2[]` beside a literal) and a `const` structure, whose rows `acc_field` must
   name through a longer receiver. Both emit the right joined rows today (r6 run; w6's .vpr read, lines 204-206). Pin r6's.
4. **encoding.md in the E4 patch describes a lint that is not there**: "`lint_held_snapshots` ... the plain one is refused where
   the function carries a group". The working tree's lint_viper.py refuses E4's text instead: 34 problems on r1_counted's .vpr, the
   snapshots kl_h2, kv_h2 and kl_h3 among them. For the joined rows it gives 16 problems on r1_eq_known_watch, and "What the
   lint asks" does not mention those rows. Land lint and text together.
5. **Record 0087 item 5 is not in either patch.** It says "**held**" for E4, and "**Limit:** each row is asserted alone ...
   exit 3, as before this record". Both are untrue once the patches are in.

NOTE
6. With E4, memory.adoc names no exit 3 at a loop beside a group any more. One is left: h57 (heap program, `reads(*p)`, a local
   that is `p` or points into K, written through in the loop) prints the right `permission` and also an internal line, exit 3
   on g5b; base exit 3. It is a wrong program. t02 (a loaded pointer of a parameter) is exit 3 too, but the page's list of
   limits has it ("a loop over a place reached through a loaded or global pointer").
7. w6 verifies on g5b and on the base, and is right: under `if (a == k)`, `k` in a member of a `const` structure and `a` a literal,
   the branch is dead (`assert false` inside it verifies; before it, it fails). For a plain `const` array (r6) it is not dead.

THE QUESTIONS
1. *At least what the invariant asks?* Yes, for the groups' permissions. Per field the joined row is the conjunction of all
   groups' rows, the invariant's own text in its order; fields are independent; the one case left out, `const` objects only,
   has blocks that are `unique`. Three groups, two sharing storage: r4 gives `permission`.
   *Exit 3 left at the loop?* On g5a the documented one (heap program, pointer local into a literal: w8). On g5b: h57 and t02.
   *Can it refuse a right program?* None found. The invariant exhales the same conjuncts and more from the same state, so a
   failing joined row means a failing invariant (reasoning; r5, the right program with rows, verifies on g5a).
2. *Can the subtraction hide a permission held twice?* No, and this does not rest on the amounts being right. A loop's body has
   only what its invariants exhaled at the entry, checked, from what the function held. Of a literal's cell that is at most
   L/(L+1), of a `const` cell alone 1/2, so no snapshot can make a `write`. A too large subtraction leaves permission outside the
   loop, and that fraction then also blocks a write inside. A negative amount fails the exhale. The snapshots are plain
   assignments; neither diff adds an inhale, an assume or an axiom. The token `kt`, which the leak row uses, is not touched.
   One effect of the smaller amount: the "ends without the permission" row at the back edge asks less, and the group's own
   invariant is behind it.
3. *The named shapes* (g5b; "both" = C23 and C++20; base = exit 3 for each, in the modes run):
   | program (S/auditor-IV/p) | shape | g5b |
   |---|---|---|
   | w1 both, w9 both | write through a pointer that is a literal's, then a heap cell's (w9 with an invariant naming the targets, and a false check after the loop) | `permission` at the write; w9's false check is reported |
   | w2 both | stale value: pointer into one of two equal literals or a heap cell, cell written by its other name | `check`, inside and after |
   | w3 both | false checks in and after a loop with a `const` array, two equal literals and a heap cell | both reported (no vacuity) |
   | w4 both | block freed in the loop, pointer may be its or a literal's | `permission` twice, `leak` |
   | w5 both | parameter equal to a literal, keep in the body (no heap) | `permission`; g5a and c2 the same |
   | w8 both | keep in the body through a pointer that is a literal's or a heap cell's, two literals | `permission`, exit 1; c2 and g5a exit 3 |
   | r3 C23 | right: pointer moves literal, heap, `const` array, with an invariant | verified; base exit 3 |
   | r1_counted C23 | right: counted block or literal, indexed, two equal literals | verified; base exit 3 |
   | r2 C23 | r3 without the invariant | refused (`null-dereference`, `permission`); base exit 3, so no loss |
   | w6 both | note 7 | verified, right; base the same |
   w7 was rejected by the front end (a literal stored in a member): it tests nothing.
4. *Texts.* encoding.md on E4 (which places, which terms, the order, the member rule, the example's form) matches the code and
   the .vpr. The joined rows' "What", order and example match r1's and r4's .vpr. Not right as they stand: issues 1 and 4.

REPRODUCED, on this machine, two at a time (S/auditor-IV/{g5b,g5b2,base,g5a,c2}.tsv; outputs in S/auditor-IV/run)
- My 12 programs (w1 to w9, r1 to r3): 63 verifier runs in all with those below, none stopped by a limit.
- g5a: r1, r4, r6, r7 `permission`, exit 1; r5 verified; r4 also in C++20. f01: two lines.
- g5b, programs of audit 1, C23: h50, h51, h30, h31, h33, h53, v_h11, v_h13 refused with their own category, h13 verified,
  f01 exit 1 with two lines, h57 and t02 exit 3.
- The two patches are the diffs that g5a and g5b were built from (compared with commits 3dd011a797 and a2da21bf90).

NOT REACHED
- The analyst's self-test counts (the 4 failing cases read in his log only), regeneration and cost table: not re-run. No g5b
  regeneration exists, so E4's effect on the corpus is not measured on top of the joined rows.
- w7's subject, a heap member that points to a literal; a keep in the body on a counted block mixed with a literal; global
  pointers; nested loops with a heap place beside two groups.
- Whether the seven new E4 .c tests in the working tree hold two groups: not read.
- For h57 the base ran in C23 only; the other programs of audits 1 and 3 were not re-run on the base.
