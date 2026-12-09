// expect: error uninitialized @ L26
// expect: error permission @ L26
// mode: c23, c++20
// twin: tests/memory/own_tree_result_nonnull.c
// Pins: 0073 items 5 and 8 (closes the NEW mutation group `assert (res != null) ==> loc(member(res, 1), 0).d_ptr_struct_0_tree` of the result's fold on demand, viper_mutate.py's lane): `tree_new` never writes `right`: the flag row of the second link's cell is the single `uninitialized` at the return
// Pre-registered from record 0073 items 5 and 8 and Audit B's probe (build/m4.5f5/s2/auditor-report-1.md), before any run on the final build; one error (UNSURE: category, as own_tree_result_nonnull_leaf_value_unset.c) First-run correction (question 160): the run reported two errors at the return, `uninitialized` (the flag row of `r->right`) and `permission` ("returns without holding the tree `r->right` owns": the held row of the link, whose fold needs the cell's value), one cause; a `permission` expect line was added, so the line moved by one.
#include <cerastes.h>
#include <stdbool.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

struct tree *tree_new(int v)
    CERASTES_ENSURES(r, (r == NULL || cerastes_owns_block(r)) && r != NULL)
{
  struct tree *n = (struct tree *)malloc(sizeof(struct tree));
  if (n == NULL) {
    abort();
  }
  n->left = NULL;
  n->value = v;
  return n;  // <- here
}
