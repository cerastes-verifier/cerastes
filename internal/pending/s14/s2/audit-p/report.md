# Audit P: PASS, nothing blocking; 5 should-fix (1 in the port's header, 4 sentences of the pages), 5 notes

Frozen binary f2 (857d0e59), 2 runs at a time through memrun, 2026-12-25 11:05 to 11:17 New York. [R] = run or read here. Programs: `p/`, outputs: `out/`, the map check: `map.py`.
No page promises more than cerastes proves; each page error below names a wrong outcome or place of a refusal or error (all fail closed).

## Should fix
1. `tests/memory/verifast/push_all.c:6` (the adaptation list). `stack_dispose` holds a real statement that the original has not, `if (head != NULL) { abort(); }` (lines 153 to 155), and the list never names it (no "abort" in line 6 [R]); stack.c's header does.
   The list also says "with `CERASTES_CHECK(head == NULL);` before it", while the check stands after the `unfold` (152 after 151) and before the `if`. The proof is not weakened: the check proves the `if` dead.
2. `annotations.adoc:1208-1209`: a loop whose condition dereferences the walking pointer is said to have its clause rejected (`cerastes-unsupported_annotation`). It is `permission` at the loop [R `b02_search_cond`; also the pin `pred_walk_limit_cond_deref.c`, and record 0077 "Not built"]. This is the first search a reader writes: `while (n != NULL && n->value != key)`.
3. `annotations.adoc:1197-1198`: "or `leak` at the closing brace of the loop's body". For the case the paragraph describes (`break` with the node unfolded, nothing folded, no `ensures`) two `leak`s stand at the FUNCTION's closing brace [R `b02_break_open_dropped`:50; the loop's brace is line 49].
   The loop's brace is right only where the function gave the node and the rest away [R `d01_break_drop_rest`:49].
4. `annotations.adoc:1186-1190` says where the two conditions are checked and leaves out the third place: `when` is asked again where the list is given back. An append meets it at once [R `d03_append_one`: `fold` ... "cannot be given back here"; with `nodes_count(list) < INT_MAX` required and the count in the invariant it verifies in both modes, `d05`]. Only error-messages.adoc:1480 says it.
5. `error-messages.adoc:1274-1314` (`leak`): "reported at the function's closing brace, whichever `return` leaks it" is no longer whole: a walked list that is dropped is reported at the LOOP's closing brace, with a text the page does not have, "may return while it still owns the list `p` that this loop walks, which its `ensures` does not hand back" [R `a11_walk_drop`:21]. memory.adoc:3168 has the place and links here.

## Notes
6. `memory.adoc:3144` "with the invariant of owning-lists and nothing else": an append also needs `&& n != NULL` (the example has it, no sentence says why); without it, `null-dereference` at the loop [R `a03_append_noinv`].
7. `memory.adoc:3172`: the insert written by hand in the lent `if` (`m->next = h`) reports `lifetime` "uses `h` after the object it points to may have ended" beside `permission` [R `a07_insert_early`]; the page names only `permission`.
8. `memory.adoc:3205` "a walk inside a walk of the same list: `termination`" holds where the inner loop does not name the outer pointer [R `d04`]; the duplicate search with `q->value == p->value` is rejected, `cerastes-unsupported_statement` at the inner loop [R `c06_dups`].
9. `tutorial/lists.adoc:258` "a predicate that carries the values, which a later version adds": out of date since the sequences chapter (older than this session, M4.5f2).
10. The port's line 108 `CERASTES_FOLD(nodes(n))` stands in "no counterpart", whose reason list (blank lines, predicates, `k`, the `else`) does not cover it or 150 and 152 to 155; the added real local `k` is named only in passing.

## 1. The port: reproduced
- Verifies in c23 and c++20 (9 functions: seven and the two getters). VeriFast on a copy (same sha256 e0f9d132..., commit 0fb63506): `0 errors found (87 statements verified)` with `-disable_overflow_check`, and without it the overflow at (98,10-12), as the header says; `testsuite.mysh` line 451 is right.
- All seven functions, statements in the original's order. Contracts at least as strong: the same count relations, `other` consumed and freed, the leak check on. The two stronger `requires` (`stack_push`, `stack_push_all`) are in the header, and I found no other.
- Line map: ALL pairs checked by script and read against both texts (not ten): each pair right, no code line missing from both lists.
- Native: gcc and clang `-Wall -Wextra -Werror` clean; a driver of mine joins stacks of 0 to 3 and 0 to 3 nodes under ASan and UBSan with the right counts and values.

## 2. The twins: reproduced, both modes
Each differs from the port in one place (diffed), and prints exactly its `expect:` rows: get_count_wrong_result `postcondition` 76; wrong_count `postcondition` 111; no_keeps `leak` 74 and `permission` 75; no_bound two `fold` at 106 (the value clause and the give-back's first condition), both from the one missing bound.

## 3. The pages: reproduced
All 12 new example programs (c23) have the outcome of their `expect:` lines, and the 9 whose transcript a page shows print that text and those lines. My ten programs (c23; * = c++20 too):
count: verified. Search (`break`, value written after the loop): verified*. Append: verified*. Tree descent (rightmost, replace): verified. Sum with the clause: verified*. `found = p`: rejected, as the page says. Insert after a search: `bool found` first verified*, early form reported (note 7); insert behind the found node verified.
`prev`: rejected, as said. `for`: verified for both kinds (a pointer declared in the `for` is `undefined`, documented at annotations.adoc:816). Walk then dispose: verified*, and with the clause verified.
Also as the pages say: unguarded `k++` `overflow`; write after the move `termination`; walk inside a counting loop verified; the clause on an owning list rejected; `do ... while` and `pp` rejected (without a measure: `cerastes-missing_decreases`).

## Not determined
The remaining "Not supported yet" outcomes (copy, filter, relink, conditional cursor, mutual, second walk under an `if`, `for` step after the move) I compared with the `expect:` lines of their pins only, not run. The exact sum over the values (`r == seq_sum(values)`) with a kept walk was not tried; no page promises it. The page build was not run.
