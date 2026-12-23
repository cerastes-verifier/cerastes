# test-mutator-c report 1 (M4.7 s4): predicate and node tests (722 (b), D1 to D5); string tests written, not run

**Outcome.** pred/: 57 files, **all pass** [R: `test-mutator-c/run5.log`, 182 passed, 0 failed, C23 and C++20 with native-ok, 2 workers, on side722's binary of 22:23 EST, sha256 copy in `test-mutator-c/bin`; run id 20261223T041639Z].
str/: 33 files written, **not run** (waiting for your word). Nothing found that verifies and should not. Nothing written in the tree; no `expect:` of an existing test touched.

## Files (land by copying each tree over `$W`)
- `$S/part-d-tests/pred/tests/memory/`: 16 positives (`fnptr_pred_*` 11, `fnptr_node_*` 5 of which `_bodiless`); `negative/`: 41 (30 `error`, 11 `rejected`).
  Each positive has an `error` twin (the harness's cross-file check passed). Each fold twin was read to fail at its intended row by message [R: direct runs of `callbacks_unbounded` (the getter clause), `callbacks_push_null`, both `two_callbacks_*_null`, `clause_forms_cast_null`, `list_fold_null`].
- `$S/part-d-tests/str/tests/memory/`: 8 positives; `negative/`: 24.
- `$S/part-d-tests/str/doc/modules/ROOT/examples/annotations/function_type_strings.c` (40 lines, `verified`, `native-ok`).
- Generators: `test-mutator-c/gen_pred.py`, `gen_str.py`. `gen_pred.py` does not produce the copied pending files (two of them edited in place: `call_uninit`, `getter_reads_callback`); edit the files, not the generator, from here on.

## What pred/ covers
Written clause forms (`!= NULL`, `!= 0`, `0 !=`, `!= (fn_t *)0`); two members, each with its own `fold` row; guarded; recursive with a count getter and both clause kinds (push, recursive `run_all`, recursive dispose); direct `cerastes_unfolding`; contract type (precondition, ensures); call while folded (`permission`); `calloc`, unwritten, re-fold with null, leak;
refused forms (`== NULL`, `== f`, `!= f`, bare, `!`, two on one member, two members compared, a getter reading the callback); D5: handler list (push with null allowed, recursive walk, dispose loop), untested, no fact, unwritten, `calloc`, contract type, tree, `owning` payload, `K **` member refused; recursion through a function without a body (predicate structure; list holder), with the accepting positive.

**Dropped from the 21 pending:** `call_fold_null` (same row as `refold_null`), `guarded_no_clause` (replaced by `guarded_fold_null`, the guard's row).

## Replaces the two Commit 5 pins
Delete `tests/memory/negative/fnptr_cell_reject_node.c` (fails after the commit) and `fnptr_cell_reject_predicate_member.c` (pins nothing). Replacements: `fnptr_node_list.c` + `fnptr_node_reject_pointer_to_pointer.c`, and `fnptr_pred_guarded.c`. Both deleted files are `rejected` twins, so no positive loses its `error` twin [I, from the twin rule].

## Predictions that were wrong (corrected)
1. A setup function with `owns_block` in `requires` and the instance in `ensures`: refused (0069 item 4). My program shape; the positives allocate.
2. `run_all(head->next, y)`: refused, the argument must be a variable (0069 item 4). My program shape.
3. `call_uninit`: `fold` and `uninitialized` both (as edg-backend-c said).
4. A `bool` getter comparing the callback: C23 refuses it for the `bool` conversion (says nothing of callbacks). The pin is now an `int` getter: three `unsupported_expression` in both modes.
5. `K **` member on a node: `unsupported_annotation` at the `owning` link ("`cb`, a pointer that is not a pointer to a structure", record 0073 item 1), not `unsupported_declaration` at the member. The text is odd for a pointer to a function pointer.
6. A function without a body with `owns_block` over a list holder is refused by 0071 item 4 before any recursion is looked at. The walk through an `owning` member is reached only by a contract-less `void fire(struct stack *s);`; it does refuse there [R].
7. Two twins of mine were wrong programs (`+ 2` overflowed; unused `inc`/`handler` warnings).

## Not pinned
Array, nested-by-value and `const` K members on a node (edg-backend-c probed them; arrays report twice). `(*h).cb != NULL` (refused per edg-backend-c; a user may write it).

## str/ (predictions only)
Headers check; positives compile with clang and gcc, C23 and C++20; all 33 are front-end clean through `$W`'s `cerastes-fe` (no warning, no error). Shapes: the comparison callback with literals, own parameters, `p + i`, a local buffer; the two-string pairing (`r == cerastes_strlen(b)`, with the implementer and the caller that confuse the strings);
a length callback; an `owns_string` callback; implementers without strings; declared-only; member and global; one string beside a plain pointer; 7 refusal pins.
Least certain: `fnptr_str_impl_needs_two_cells` (`function-type:permission`); the refusal tags `unsupported_expression` (today's fence's tag and edg-backend-d's probes); `unsupported` versus `string` for the guarded atom in a type.
**Overlap:** edg-backend-d's `progs/fnptr_str_*` share my names in places (`member`, `edit`, `length`, `declared_only`): land one set, and its report may move my predictions.

## Cost
Whole pred/ set at 2 workers: 4 min 23 s [R: run4, 04:11:52 to 04:16:15]. Slowest timed alone: `fnptr_node_payload.c` 6.2 s, `fnptr_node_contract.c` 6.1 s [R]. More files than the briefing's "about 30"/"about 24": if you want fewer, the cheapest cuts are `reject_clause_{two_members,equal_designator}`, the `direct_form` pair and the `bodiless` pair (not the list recursion pin).

No lint and no mutation run on these (not mine). No process of mine is left.
