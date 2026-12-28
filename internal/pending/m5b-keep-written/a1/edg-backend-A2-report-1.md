# edg-backend-A2, report 1: 0035 (rule K) committed on branch `0035` (53a6d891fb) and merged into F (11651d4f94)

Diff: `git -C <C> show 53a6d891fb` (il.c + test + pending note; the four recordings are large).  Merge conflict only in
`edg_x86_64_cp/changes.log` (both added a line): resolved by keeping both, sorted.

## What was built (il.c, `mixed_regions_in_expr_tree`)
The walk stops below an `enk_constant` (and below an `enk_temp_init` of `dik_constant`) whose constant lies in file scope
**and whose whole subtree** (every expression node it records, at any depth) is in file scope and names no variable of a
block.  Otherwise the walk goes on exactly as upstream, so both kinds of node count as before.  That is the record's "the
verdict is the walk's over the whole subtree", stronger than the briefing's "whose own expression is absent or in file scope"
(root only): under a file-scope constant any function-region node or block-scope name keeps the old verdict.  `tree_has_matching_node`
is the old `expr_tree_has_matching_node` taking a constant too; the old name is a wrapper.  The `enk_temp_init` case is mine
(a reference to a constant as the sentence means it); say if it should go.

## The five callers [read]
A verdict can change only for a tree with **function-region nodes of its own** whose **only** file-scope nodes are below
clean file-scope constants; a file-scope root with no function-region node is not mixed before or after, and one with such a
node is mixed before and after.
1. `interpret.c` 36857 (`evaluate_expr`): the site of the drop.  A now-unmixed local tree is put on the file-scope local
   constant as every all-local tree already was; `move_local_constant_to_il`/`alloc_unshared_constant` then move it to a
   scope reference (caller 2).  [run: the four forms and the enumerator]
2. `il.c` 5687 (`fix_memory_region_problems_in_copied_constant`): root is function-region by its condition.  Unmixed now
   means the tree is referenced as it is, not copied; the file-scope nodes under its constants are reached through those
   constants, which are IL entries (as a shared variable is), so nothing is left orphaned.  The stock `cpfe` runs with code
   generation read the IL back [run]; the `changes` suite is clean [run].
3. `exprutil.c` 10182 (template argument): `extract_constant_from_operand_with_fs_fixup` has run; `do_fs_constant_fixup`
   asserts `!has_non_file_scope_ref(cp)`, which tests `cp->expr`'s root region, so a surviving expression has a file-scope
   root: no verdict changes.  The assertion itself does not call the mixed test.
4. `expr.c` 54758 (cp-gen builds only): under `in_file_scope(*epp)`: no change.
5. `expr.c` 54768 (cp-gen builds only): root function-region; unmixed now skips a `copy_expr_tree` whose result upstream
   discards, and that copy aborts on a statement expression: one path to an abort fewer.

## Tests and runs
`GH-kept-expressions.sft.cpp` (enumerator; initializer (c09's form); a cast's bound (x9's); a case label (dropped_case's);
a declared array's bound (z21's); a tree naming a block-scope constant) and `GH-kept-expressions-stmt-expr.sft.cpp` (x9's
with its statement expression).  All 7 regexes hit on the recordings and none on unmodified `6c9d69db9f` in the same mode
[run].  `changes`, both 64-bit configurations, on `53a6d891fb`: 0 differences from its expectations [run] (86 and 98 non-PASS
lines, as upstream's).  `edg-collect-changes --check` passes with a number for `#?` [run].

## For you
- **Found beside it, on unmodified upstream [run], not fixed (not mine to scope):** `cpfe-cp --g++ --c++20` aborts with
  "check_for_and_take_source_seq_entry: wrong entry" on `int f(int n) { (void)sizeof(((int (*)[({ int q = 3; q; })])0)[0][0]); return n; }`.
  K makes more programs reach it (those whose bound was dropped, x9's form); `cpfe` and `cerastes-fe` are not C++ generators.
  The stmt-expr test carries the `ABORT` line in `edg_x86_64_cp/changes.log`.  A bug file is yours if wanted.
- An all-local tree that names a block-scope constant and a default argument is now kept (it was mixed only through the
  constant): the test's `local_variable` records it.
- Audit, try first: a constant whose own expression reaches function memory (the old verdict must hold); IL write/read of a
  lerk'd tree with constant nodes (`--instantiate` paths); the `enk_temp_init` case.
