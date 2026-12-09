# Re-read A-2 report (M4.5f5 session 1): the fixes after Audit A
(saved by the orchestrator from the auditor's hand-back, in substance; auditor instance af616f66b0408be99, Fable)

Snapshot `c4bb7400`, diff `50d1df3e..c4bb7400 -- src tests`. About 30 minutes. No advisor call. Nothing edited; audit
worktree clean; no process left. Scratch: /tmp/claude-1000/s/334722679420/scratchpad/reread-a2 (2 MB).

## Verdict
**No blocking issue.** No fix changes what a program verifies, no refusal lost, no expected error became `verified`,
no inhale/assume/axiom added. Two small should-fix items (test strength) and five notes.

## Answers
1. **No fix changes what verifies.** encode.cpp:7199-7240, 35857-35861: `list_shape_refusal` gains one arm inside the
   branch that already refused (text and home only); probes: an `owning` `int *`, `char *`, `_Bool *` payload beside
   two links (C23, C++20) rejected exit 2 at both owning members naming Part P; `owning double *` keeps M8.
   lower.cpp:10118-10122, 10678-10682: early returns after a recorded internal error on a path the driver cannot
   reach; lower.cpp:27208-27283: message text only. check.cpp, vir.h: comments and texts only. Self-test at SNAP: 4272
   + 982, 0 problems; identical to a2-selftest-7; differs from a3sf/selftest only in treea2_leaf and
   treea2_shared_subtree.
2. **Each `expect:` correction justified.** All 16 changed/new tests match their `expect:` lines against SNAP's binary,
   C23 and C++20 (32 runs); the nine corrections add expected errors (never remove) or change the body to silence a
   warning with the `expect:` line untouched; run 1's log shows each added line as "unexpected error"; none of the 16
   existed at 678cfbe8 (invariant 1); own_tree_loop_two_instances.c still verifies.
3. **The seven new twins:** one error each, both modes, at the stated line: sibling_row_return L24 ("returns while
   `t->left` and `t->right` point to the same node"), sibling_row_call L30 ("calls `tree_noop` while ..."),
   loop_back_edge_same L26 ("... may be for the same object when an iteration ends"), drop_right_instance L20 `leak`,
   drop_right_site L20 `leak`, free_right_dangling L27 ("returns without holding the tree `t->right` owns"),
   free_left_dangling L27; but the two `free_*_dangling` do not isolate their cause (issue 2).
4. **The rewritten self-test cases:** treea2_shared_subtree yes (one error, the sibling row at L147; with the row
   replaced by `assert true`, Viper's own fold fails at L148); treea2_leaf only in part (issue 1).

## Issues
1. **Should fix (small): treea2_leaf no longer detects a missing empty-instance fold of one link**
   (selftest_cases56.inc:297-321): `requires tree(s->root) && s->root == NULL` leaves a spare `PL_tree__0(null)`;
   mutants: dropping either link's empty fold verifies, both fails; the old result-instance form pinned each fold.
   Fail closed either way. Fix: `pb_has(k, "fold acc(PL_tree__0(null), write)", 2U, 2U);`.
2. **Should fix (small): the two `free_*_dangling` twins fail the same way without the `free`** (lines 19-27 each):
   reading `c->left`/`c->right` opens `c`, never folded back on the non-leaf path. Isolating form: `else {
   CERASTES_FOLD(cerastes_owns_block(c)); }` in the inner `if`: one `permission` at the closing brace (L29) from the
   freed path only; the control with both branches folding and no `free` verifies. Audit A's E7 had the same confound.
3. Note: five twins' headers say "before any run" but run 4 rejected them (`logical_operand_parentheses`); no
   first-run correction sentence; whether an `expect:` line changed between runs 4 and 5: not determined (the
   rejected `requires` lines in run 4, L16/L23, equal SNAP's, so no header line was added or removed).
4. Note: three corrected headers (own_tree_leaf_left_unset.c:7, _right_unset.c:7, own_tree_member_order_left_unset.c:7)
   misname one of the two `permission` errors (the build: "promises the tree `r->left` owns on return, but it may share
   a block with a block site of the `ensures`" and "returns without owning the whole allocation `r->left` points to");
   the `Pins:` line still describes a fold on demand's held row. Expectations right (three errors, one cause).
5. Note: the two new null checks share one message (lower.cpp:10120, 10680); each `ru` case can reach only one site,
   so both are covered; distinct texts would pin it.
6. Note: the tree's loop-measure text (lower.cpp:27282) has no test (probe prints "termination: the tree `t` owns
   may not get smaller in this loop"). Message only.
7. Note: no test pins the Part P home text (the harness checks tag and line); an `owning char *` beside a link is named
   Part P too (one `char` object is a payload the record builds; a string is M4.6). Fail closed.

## Reproduced
All 16 changed/new tests at SNAP's binary, both modes; the self-test and the two directory comparisons; Silicon on the
two rewritten cases and five mutants; twelve C probes (five `free_*` variants, five payload refusals, the loop-measure
text); frozen binaries' sha256 = a4/bin = the main build; main src had no diff vs SNAP.

## Not determined
native-ok of own_tree_loop_two_instances.c (not re-run; run 2's log has no failure); the five twins' pre-run-5 files;
a full regeneration against Audit A's snapshot (rests on the diff and the identical self-test output); a source mutant
removing either null check (needs a build); viper_mutate on the new tests; the lint (AL).
