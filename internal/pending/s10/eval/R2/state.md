# R2 state (security evaluator, S10 session 1): closed at the hand-back

## Done
- Read: the briefings, dossiers common and A1, A1's ledger, state, confirm, bug 0005; records 0039 (all), 0026 (context, items 1 to 3);
  LC: `order_rel`, `register_access`, `mem_read`, `struct_cell_write`, `cell_write`, `ptr_use`, `address_or_null`, `struct_ptr_uses`, the keys
  (`key_of_addr`, `leaf_key`), `memory_fields`, `writes_cell`, `touches_cells`, the record of a call (26440-26760), `comma`, `branch_body`, `add_branch`,
  `branch_logical`, `branch_cond`, `full_exprs`, `lower`, the heads of `member_addr` and `elem_addr`; CC: the `Sequencer` (keys, `pair`, `expr`);
  EC: the list refusals, `first_effect`, `list_element_has_effect`.
- 20 hypotheses in ledger.md; seven findings in findings/ (F-R2-01 to -07: program, twin, claim, cause); every F program was run again under its name.

## What I learned about the code
- Only two kinds of row have nothing of Silicon's behind them AND read state: the `lifetime` row of `ptr_use`/`struct_ptr_uses` and the `unsequenced`
  rows. Permission, flag and precondition rows placed too early end in Silicon's own error (status 3), value rows do not care where they stand.
- A `lifetime` row is placed by the set of the pointer's VALUE. What protects it from a `free` in the same full expression is (a) the `lv` record and an
  `unsequenced` row for a sibling, (b) the comma floor or a guard's set for what C orders. (a) fails where the use's node is an ancestor of the free
  (F-R2-03); (b) fails in the base half of record 0026 (F-R2-01). `struct_ptr_uses` has neither record (F-R2-06).
- `order_rel`: an ancestor is "ordered" except two writes; wrong for a read above a write with no sequence point (F-R2-04).
- A branch's guard for `&&`/`||` is the temporary the branch overwrites (F-R2-07); `?:` guards by the condition's value and is right.
- The equal-key skip held in 18 forms: the static rule or a row caught every one.
- `address_or_null` serves two purposes (no liveness row; no null row in `member_addr`), and a null constant in a `?:` satisfies it (F-R2-02).
- The bench: `a[<comparison>]` is refused in c++20 (`char_subscripts`); a comma whose left operand has no effect is refused; initialize `*q` before `kill(q)`;
  a callee without a body gives a false native "witness".

## Next (for a successor)
- F-R2-07's breadth: the stale guard with `lv` rows (`(c || kill(q)) + (q == r)`), with two branches, with a write inside the operand, nested `&&`/`||`.
- F-R2-01's breadth: other rows in the base half (an aggregate leaf, a stored pointer, `struct_ptr_uses`), and step 2 reached by two frees alone.
- F-R2-03: `<` and `-` cannot be witnessed by that cause alone (the other operand is dead too and its own row fails); look for a consumer that ASan sees.
- Not reached: H20; H15's other sites (a guard that reads memory, count 0 ranges, member and global array sites, a function type's contract); H16 through a
  call's result; H17 in loop conditions, `return`, `for` steps; an `owning` parameter and a global-held block in H07; leak, overflow and flag rows (left to A3, A4, A6 as the briefing says).
