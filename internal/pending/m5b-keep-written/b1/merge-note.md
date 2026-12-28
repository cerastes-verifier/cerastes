# For S18: the merge of f7956220ce (S15 session 3, M4.5e3 session 2) into m5b-keep-written (half B, Commits 1 and 2)

First parent c64f820526 (Commit 2), second f7956220ce, merge base fceea164a0.  Pin: ours, 27b2162025.  Tree: S/merge.
Script that makes encode.cpp from the conflicted file: S/edg-backend-M/resolve2.py (domerge2.sh runs the whole merge).

## Correction to what you were told earlier
S15's gate for its newly accepted cells STAYS (`computed_null`, `reject_computed_null`, `picked_address` with its refusal of a
bare address, `NewPointerCells`, `has_new_pointer_cells`, `base_held_const_struct`, every call): it asks OUR `null_as_written`
and `address_as_written`, rejects (`reject`, `rejected_globals_`), and ours' note for every other cell stands behind it.
Only S15's COPIES of the eight first-text functions are gone (ours are the one definition, further down the file).

## src/backend/encode.cpp: the resolutions
1. The four textual hunks (the computed-null sites): S15's refusal for its new cells first, then ours' note.
2. S15's copies of the eight first texts: removed.
3. S15's two new `expr_node_from_constant` (folded callback cell, C struct copy): `written_expr`.
4. `folded_const_path`: the subscript index asks `kept_constant` (record 0084 C2).
5. New, decided by the orchestrator (S/edg-backend-M/path-read.diff): one walk of a `const` object's own written list takes
   `[]` steps (`const_path`, `walk_written_list`; the rule is the comment above `PathStep`): `member_of_const_object` (nulls;
   addresses keep `.` steps alone) and `copied_object_list` (`t = T[1]`, `B.it[0]`) use it.  S15's newly accepted cells read NO
   element step (`null_as_written(c, 0, false)` in `computed_null` and its two sibling calls): its own pin `G[2] = {Z[0], &g}`.
6. New (S/edg-backend-M/typedef-count.diff): an array count with no written bound passes the typedef/`typeof` road, and the
   last gate under `typeof`/`decltype`, only where a `const` array's own initializer gave it (`counted_by_program`); the
   operand of `sizeof` is not asked on that road (the last gate judges it, as before).

7. New, after re-read E4 (S/edg-backend-M/sysenum.diff): in C1 itself, an enumerator of an enumeration that no verified file
   declares (`library_enumerator`: the named copy and the definition) meets no clause; `folded_const_element`,
   `folded_const_member_element` and `fn_table_element` ask `kept_constant` on their index.  The hole was in Commit 2 alone too.
8. scripts/format.sh applied (white space only).

## The last gates, in Encoder::run (ours stay last)
check_block_static_assertions, check_dropped_clauses, sweep_unread_ghost_code, reject_mentions_in_spec_bodies,
reject_private_names_in_contracts, reject_unread_lambdas, reject_bounds, **check_vouched_constants** (record 0084 C3: the last
line; a new gate goes above it).

## Documents
`internal/questions.md`: the two hunks were 1978 and 1531 before and after the owner's answer: the answered text (theirs).
`internal/status.md`: both sides.  `internal/handoff.md`: the orchestrator's (left in conflict in S/merge).

## Tests added by the merge
The 13 files of S/drafts/merge/tests (listed in S/edg-backend-M/drafts-files.txt), staged in S/merge.
