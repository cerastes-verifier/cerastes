# Re-read B-2, second pass: probes run, follow-ups read
(saved by the orchestrator from the auditor's hand-back, in substance; auditor a0bc3f62aa87e6aa7, Fable; evidence in
/tmp/claude-1000/s/480463328446/scratchpad/rereadb: sources, run.sh, out/<name>.<new|old>[.cxx].txt)

"new" = the audit worktree's build (cmp-identical to build/m4.5f5/s2/b2/bin at 04:54 UTC); "old" = b1/bin. At most 4
runs at once; no runner active; 0 java at the end. No advisor call; nothing written in either worktree.

## Verdict
**No blocking finding.** Every probe behaved as the reading predicted: the fix closes issue 1 in every order and count
tried; the note-5 change refuses only the macro-wrapped store. The follow-ups (346b281a and the record) close issues 1
and 2 and notes 3, 4, 5b, 5c and 6. Open: note 5a (bookkeeping), one header slip, two new fail-closed notes.

## Probes
- **Issue 1 (a1-a13):** all 13 refused on new with the reader's `unsupported_annotation` (also refused on old,
  mostly by the check.cpp backstop with `unsupported_expression`): `[n][m][inst]`, `[n][inst][m]`, `[inst][inst]`,
  `[inst t][inst u]`, `[n][inst]` with no cycle / unheld, mutual with the other function implied (a7) or integer
  (a8), one attribute `(n, inst)` ("beside another component"), `[inst][n > 0]`, `[n > 0][inst]` (c++20: "a measure
  that is not an integer"), the macro spelling `[n][P(t)]`, mutual `[n][inst]` on both declarations. a5, a6 confirm
  note 7 (the first rule's refusal is reported).
- **Note 5 (m1-m13):** only m1 differs between old and new: `t->left = ID(t->left)`: new one reader refusal at the
  store (L5, both modes); old two `unsupported_expression` (one at the `#define`). Plain and parenthesized stores
  verify (m2, m3); a cast around the call refused (m4, older rule); `t->left` spelled through a macro body refused
  (m5, m6, m12: "an argument of "id" ... not a constant or an unmarked variable (M8, decision 0069 item 4)", same on
  old); a macro-expanded call as an initializer, an assignment to a local, a returned value verify (m7, m8, m10); a
  void call through a macro refused (m9, same on old); stores of a call with no instance: lifetime + permission (m11,
  m13, same on old).
- **The two pins on the old binary:** own_tree_reject_store_from_macro.c: old two rejections (L23 the `#define`, L29),
  new one at L29: the pin pins the fix (closes note 6). own_tree_reject_measure_two_decreases_reversed.c: old
  `unsupported_expression` L20, new `unsupported_annotation` L20.
- **Issue 2:** candidate x1_other_unfolded.c: one `termination` at the call (both modes); mirror x4_positive_mirror.c
  (descends in `t`) verifies; the committed own_tree_rec_other_tree_unfolded.c: one `termination` at L34 with the
  measure's note, both modes (closes issue 2).

## Follow-ups read (de82c6a9..346b281a, and the record)
Record 0073 states the macro store (item 11, "Not built"), matching m1 and m7/m8/m10 (closes issue 1). The two needles
end in " (record", each matching only its own arm (closes note 3); the two integer-first cases (closes note 4); the
rebuilt self-test (04:19) run: 4284 + 1006, 0 problems, identical to st8 and b2/selftest. The two closing twins
reproduced in both modes (own_tree_result_nonnull_right_unset.c: uninitialized + permission at L26 only, one edit;
own_tree_result_shared_child.c: one permission at L27 "`r->left` and `r->right` point to the same node"). The header
edits close notes 5b and 5c; no existing test's expect line changed in the diff.

## Still open
1. Note 5a (bookkeeping): three headers cite question 160 for an ADDED expect row, which questions.md:1726 says 160
   does not cover (precedent 497/498): own_tree_callarg_clear_unowned.c, own_tree_callarg_store_loop_unowned.c,
   own_tree_result_nonnull_right_unset.c. Nothing weakened; no status/questions entry yet.
2. Note (trivial): own_tree_rec_mutual_mixed_no_descend.c says "the two added `decreases` lines"; one was added.
3. Note (new, fail closed, same on old and new): an argument `v->m` spelled through a macro body (`#define LEFT(t)
   ((t)->left)`, `id(LEFT(t))`: m5, m6, m12) is refused; the record covers it only as "any other argument"; no pin;
   accessor macros are common: a sentence beside D-2 and a pin of m12's shape.
4. Note (new, out of scope, fail closed): a void call through a function-like macro as a statement is refused with two
   `unsupported_expression`, one at the `#define` (m9, x2_void_macro_plain.c, x5_void_macro_semicolon_free.c with
   `do { nop(x); } while (0)`); the same on the session-base binary: not this session's change; whether it is a known,
   pinned limit not determined.
