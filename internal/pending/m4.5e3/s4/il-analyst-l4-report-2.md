# il-analyst-l4 report 2 (M4.5e3 s4): the four edits after re-read M-R (auditor-report-5.md)

**SRC F2 FINAL 3.**  All four edits are in X/src (nothing in W).
1. `note_member_ground`: the line is `assert block_of(loc(member(X, k), c)) == member(X, k)`.  Same map entry, same places.
2. Its comment and `FqClass::held`'s: a parameter has a ground term only with an atom in `requires`; `held` = some site has a cell of the element's type, not that it holds the slot.
3. Note 3 built (about 12 lines, `contract_read`, member arguments alone: `count_sibling`): a disjunct whose place is a member with another number does not count as holding.  So the line's condition is wider
   than before: a held sibling (array or scalar) no longer suppresses it (w4.c `new_held`, w1.c `one_held` gain it).
4. encode.cpp refusal: "... or through a local pointer variable whose address is not taken".
Evidence (D = S/il-analyst-l4): self-test 6,050 / 1,948, 0 problems (D/st3); S/base/st 11,938 and S/f3-v0/st 12,010 identical; against report 1's self-test only the two fqa_unheld_* differ, by the line.
Against frozen m2, both modes, text only (cmp2.sh, cmp2.py): the 20 F2 files of X/tests emit identical `.vpr`; the two rejection files differ in text, same tags and lines; the drafts, x1, x2, x3, w1, w4, w8, a27m
differ by ground lines only (w1 one more line, w4 two more: note 3).  Silicon (run8.log): x1, x2, x3, a27m, w1, w4, w8 exit 1 with no internal row; forall_member_unheld.c verified;
forall_member_unheld_wrong.c's 11 rows match in c23 and c++20.  A global array with no atom (D/p3/gn.c): exit 1, clean.
Still exit 3, as before (fail closed): a parameter with no atom in `requires` (x4.c, also on the base), a body false only at an index other than 0 (h8.c, formals too).
Not run: the lint (it pins the old line: lint-owner3 moves it), run_tests.py.  The two new self-test cases were run again after the change: both PASS (run_st3.log).
