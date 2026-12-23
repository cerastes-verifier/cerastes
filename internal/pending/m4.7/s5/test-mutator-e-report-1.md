# test-mutator-e report 1: Part N1's tests corrected, extended and run (mutation lane running)

**Outcome.** No must-fail program verified, on any run. After the corrections below every test passes on the snapshot
(`$S/frozen/n1f`): first run 277 passed, 17 failed (all faults of tests or predictions, listed); the corrected 11
files rerun: 22 passed, 0 failed [R] (`test-mutator-e/run1.log`, `run2.log`). Longest single run 15.8 s
(`pred_place_byref.c` c23; `test-mutator-e/times/out.txt`, four at a time, 95 runs of the positives and heavier files).
Files: 18 positives, 95 negatives under `$S/part-n-tests/tests/memory{,/negative}/`; `two/` not run (not for this commit).

## Corrected (question 160; each file says its reason in its header)
| Test | Change | Reason |
|---|---|---|
| `passed_on.c` + `passed_on_after_dispose.c` | `keep_starred` removed | C++ keeps `*&*n` (refused); now `starred.c` (`// c-only:`), `starred_after_dispose.c`, pin `reject_starred.cpp` |
| `byref_folded_stack.c` | second line `null-dereference` | `&s->head` of a folded stack; no `requires` can remove it (tried `s != NULL`) |
| `filter_stale_read.c` | the check is over `next == NULL` kept in a `bool` | one error instead of `check` + `lifetime` + `pointer-comparison` |
| `clear_no_dispose.c` | two `leak` lines | two leak rows with different texts (dropped instance; `perm <= write` for an empty dropped list) |
| `ensures_only_no_store.c` | two `permission` lines | the separation row at the RETURN and the held row both fail (see below) |
| `filter_no_store.c`, `pop_no_store.c`, `reject_call_argument.c` | unused local / `(void)pv` | EDG warns "set but never used" in C++; `(void)x` is no use to it; tests are warning-free |
`reject_*` pins of test-mutator-d otherwise matched; the lone-`owns` predictions (question 802) hold unchanged.

## Added
- Question 802, condition 5: `create_destroy.c` + `create_entry_false`, `create_after_false`, `destroy_after_false`,
  `destroy_then_unfold`, `destroy_twice`, `create_over_old_list`, and 8 `reject_alone_*`. These are il-analyst-f's
  programs; their lines came from output, the header says so (not pre-registered).
- `fnptr_place.c`, `fnptr_plain.c` (`function-type:permission`): both pass under Silicon.
- Pins: `reject_owns_elem`, `reject_owns_twice`, `reject_getter_first`, `reject_lemma`, `reject_unfolding_ensures`
  (`ensures` and inside `cerastes_old_value`), `reject_getter_invariant`, `reject_other_places` (`cerastes_old(*n)`,
  `*gpp`, `*r`), `reject_pointee_type` (5 lines), `reject_pointee_void`.
- Beyond the briefing (part-n.md "one program each", record 0076 item 14; the set had no ordinary loop that verifies):
  `item14.c` (loop with and without the cell in its invariant, `n = &m->next`, a lend after `unfold`) and
  `loop_nulls_cell`, `loop_false_after`, `assign_no_refold`, `lend_folded`, `end_leak`.
- Page pair: `$S/part-n-tests/doc/predicate_place.c` (tags `list`, `filter`, `caller`; `main`, native-ok) and
  `predicate_place_error.c` (tag `source`); 12 harness runs pass, both compile `-Wall -Wextra -Werror`.
  Message, both modes: `permission: calls \`drop_negative\`, which needs \`nodes(*n)\`, which this function does not hold`
  (L43). `check_doc_examples.py` calls them orphans until the page includes them.

## Facts you may want [R]
- "Another pointee type" cannot be a `frontend-error` test: in C the front end alone prints warning `#167-D`; it is
  an error under `cerastes verify`. So `rejected incompatible_param` (as `ptr_arith_reject_int_minus_ptr.c` does).
- The separation row at a return is NOT without a program: `ensures_only_no_store.c` and `loop_nulls_cell.c` fail it
  (message "`*n` may point to the object that holds it"). The held/liveness row fails beside it at the same line, so
  only the harness's count of errors, not the set of (category, line), tells the row is there.
- Not of Part N: `nodes_push(NULL, -1)` is refused ("neither a constant nor an unmarked variable", 0069 item 4):
  `-1` is no constant to that rule, also for a parameter the instance does not name.

## Not done
- `pred_place_*` were run from my own tree (`test-mutator-e/tree`, a copy of `n1f-wt` with the frozen binaries and
  its own EDG stamp); nothing written under `$W/tests` or `n1f-wt`.
- I have no tool that sends a message without ending my run: this file is the short message.
