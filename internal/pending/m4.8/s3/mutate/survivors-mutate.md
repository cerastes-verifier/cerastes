# mutate.py over the doc examples and the mask positives: the survivors (M4.8 last session, test-mutator-M3, 2026-12-31)
Run: clang4, build 442d031b66 (before Commit T). Unexplained survivors: doc 2,639, mask 71 (`mutate-report.txt.xz`).

### doc: unexplained survivors by operator and place
| operator | statement | condition | requires | ensures | invariant | check | pure/predicate body | other | total |
|---|---|---|---|---|---|---|---|---|---|
| literal | 962 | 49 | 221 | 43 | 19 | 20 | 33 | 45 | 1392 |
| drop-conjunct | 5 | 6 | 90 | 183 | 136 | 50 | 8 | 0 | 478 |
| delete-stmt | 375 | 0 | 0 | 0 | 0 | 0 | 1 | 0 | 376 |
| relop | 42 | 61 | 148 | 23 | 0 | 1 | 25 | 2 | 302 |
| swap-logic | 3 | 1 | 15 | 8 | 6 | 15 | 3 | 0 | 51 |
| swap-arms | 19 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 19 |
| drop-marker | 1 | 0 | 0 | 0 | 0 | 0 | 0 | 11 | 12 |
| swap-logical | 2 | 0 | 0 | 0 | 0 | 0 | 3 | 0 | 5 |
| swap-marker | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 4 | 4 |
| total | 1409 | 117 | 474 | 257 | 161 | 86 | 73 | 62 | 2639 |

### mask: unexplained survivors by operator and place
| operator | statement | condition | requires | ensures | invariant | check | pure/predicate body | other | total |
|---|---|---|---|---|---|---|---|---|---|
| literal | 21 | 0 | 5 | 3 | 0 | 0 | 0 | 0 | 29 |
| drop-conjunct | 0 | 0 | 3 | 10 | 6 | 0 | 0 | 0 | 19 |
| delete-stmt | 1 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 1 |
| relop | 0 | 0 | 1 | 1 | 0 | 0 | 0 | 0 | 2 |
| swap-logic | 0 | 0 | 0 | 5 | 0 | 0 | 0 | 0 | 5 |
| swap-bitwise | 15 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 15 |
| total | 37 | 0 | 9 | 19 | 6 | 0 | 0 | 0 | 71 |

'other': {'other-annotation:decreases': 41, 'outside a body': 15, 'other-annotation:lemma': 6}


'other': 41 in a `decreases`, 15 dropped or swapped markers, 6 in a lemma clause (none read one by one).

## Which were run as programs (step 1; an annotation counts as run when its function is executed)
| place | survivors | run: main reaches it | run: only by the bounded-input harness | not run |
|---|---|---|---|---|
| statement | 1446 | 753 | 158 | 535 |
| condition | 117 | 42 | 34 | 41 |
| requires | 483 | 151 | 98 | 234 |
| ensures | 276 | 67 | 38 | 171 |
| invariant | 167 | 35 | 47 | 85 |
| check | 86 | 51 | 7 | 28 |
| pure/predicate body | 73 | 0 | 0 | 73 |
| other | 62 | 0 | 6 | 56 |
| total | 2710 | 1099 | 388 | 1223 |

## 30 executable-statement survivors that no run reached, read by hand (seed 20261231, from 535)
Value never read or overwritten 16; equivalent 6; the contract says less than the code does 8; dead code 0; a wrong program 0.
1. memory/pointer_arithmetic_contract.c:34:18:literal:6->5  -- unread: a[1]=6 never read by a contract: find's result is only range-checked, e - b is 2 for any values
2. memory/pointer_arithmetic_contract.c:34:21:literal:7->6  -- unread: a[2]=7: the value looked for; find's result is only range-checked
3. annotations/forall_function.c:44:24:literal:4->3  -- contract: a[3]=4 -> 3: the check says nonneg of all four; still true
4. tutorial/calls_clamp.c:28:18:literal:3->4  -- equivalent: clamp(-4, 0, 10) is 0 as clamp(-3, 0, 10) is
5. memory/pointer_arithmetic.c:17:24:literal:4->3  -- unread: a[3] never read (the function returns a[2])
6. error-messages/permission_list_fixed.c:32:14:literal:0->1  -- unread: n->value is written and the list freed; never read
7. memory/predicate_list_node.c:53:3:delete-stmt:l = nodes_push(l, 1);->;  -- contract: a push deleted: the ensures only says nodes(r)
8. memory/heap_struct.c:17:12:literal:1->0  -- contract: the value returned when calloc fails: main has no ensures
9. memory/compound_literal.c:32:40:literal:2->1  -- unread: the literal's y is never read
10. memory/block_guard_consume.c:25:8:literal:1->2  -- unread: *p's value never read (maybe_free reads c)
11. annotations/forall_function.c:46:3:delete-stmt:(void)a[0];->;  -- equivalent: (void)a[0]; is a read with no effect
12. memory/pointer_arithmetic.c:17:18:literal:2->3  -- unread: a[1] never read (the function returns a[2])
13. memory/struct_pointer_member.c:35:21:literal:0->1  -- unread: s.x never read (inc increments s.q->x)
14. tests/scalar/mask_near_miss.c:22:18:literal:253->252  -- equivalent: and_254(252) is 252 as and_254(253) is
15. verifying/string_h.c:15:12:literal:4->5  -- equivalent: a destination one byte larger: strlen of the copy is the same
16. memory/owning_local_handoff.c:18:10:literal:3->2  -- unread: *t's value never read before the free
17. memory/range_set.c:11:3:delete-stmt:(void)n;->;  -- equivalent: (void)n; has no effect
18. tests/scalar/mask_remainder_closed.c:59:40:literal:4294967296LL->4294967297LL  -- equivalent: the argument 2^32+1 becomes 1 as unsigned, and its low byte cleared is 0 as before
19. memory/block_guard_borrow.c:13:10:literal:1->0  -- unread: *p's new value: no contract or later read names it
20. memory/forall_global.c:22:16:literal:100->101  -- contract: limit[i] = 101: the contract says only positive_at
21. error-messages/invalid_free_fixed.c:15:3:delete-stmt:*p = 0;->;  -- unread: a store into a block that is freed next
22. verifying/strict_init_marked_argument.c:20:3:delete-stmt:fill(p);->;  -- contract: fill(p) deleted: the block is freed unread; no ensures asks for a value
23. memory/compound_literal.c:32:40:literal:2->3  -- unread: the literal's y (3 for 2) is never read
24. memory/forall_member.c:36:31:literal:9->10  -- unread: val[3] is cleared before it is read
25. annotations/forall_function.c:44:21:literal:3->2  -- contract: a[2]: the check says nonneg only
26. tutorial/aggregates_points.c:45:44:literal:6->5  -- unread: y is cleared before it is read
27. memory/heap_block_through_pointer.c:15:12:literal:1->2  -- contract: the failure value 1 -> 2: the ensures says only r != 0
28. memory/loop_keeps_members.c:21:31:literal:4->5  -- unread: a[3] never read
29. memory/vlibc_alloc.c:23:25:literal:1->0  -- contract: main's exit status: no ensures on main
30. memory/struct_parameter.c:25:22:literal:1->2  -- unread: pt.x's initial value goes to pt.y, never read
