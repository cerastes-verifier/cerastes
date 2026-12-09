// expect: error termination @ L34
// mode: c23, c++20
// twin: tests/memory/own_tree_rec_both_trees.c
// Pins: 0073 item 10 and probe q1d_other_tree (the auditor's form, re-read B-2 issue 2): `u` is UNFOLDED (`u->left` is read) and the call `tree_other(u->left, t)` hands over a subtree of the OTHER tree `u` in the measured position: the nested fact of the unfold of `u` exists, but it is about `u`'s subtrees, not `t`'s: one `termination` at the call (the existing own_tree_rec_other_tree.c calls with nothing unfolded, so it has no nested fact at all; this one guards the nested fact of the wrong tree). Both trees are consumed (`u->right` disposed, `u` freed, `t` and `u->left` by the call): no leak
// Pre-registered from record 0073 item 10 and Audit B's probe (build/m4.5f5/s2/auditor-report-1.md), before any run on the final build; one error
#include <cerastes.h>
#include <stdbool.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

void tree_dispose(struct tree *t)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
{
  if (t != NULL) {
    tree_dispose(t->left);
    tree_dispose(t->right);
    free(t);
  }
}

void tree_other(struct tree *t, struct tree *u)
    CERASTES_REQUIRES((t == NULL || cerastes_owns_block(t)) && (u == NULL || cerastes_owns_block(u)))
    CERASTES_DECREASES(t == NULL || cerastes_owns_block(t))
{
  if (u == NULL) {
    tree_dispose(t);
    return;
  }
  tree_other(u->left, t);  // <- here
  tree_dispose(u->right);
  free(u);
}
