// expect: verified
// expect: native-ok
// mode: c23, c++20
// The measure of a recursion over a tree, written: the `requires` of `tree_both` holds two trees, so none is implied, and `CERASTES_DECREASES` picks the first.
// Derived from tests/memory/own_tree_rec_both_trees.c.
// tag::source[]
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

void tree_both(struct tree *t, struct tree *u)
    CERASTES_REQUIRES((t == NULL || cerastes_owns_block(t)) && (u == NULL || cerastes_owns_block(u)))
    CERASTES_DECREASES(t == NULL || cerastes_owns_block(t))
{
  if (t == NULL) {
    tree_dispose(u);
    return;
  }
  tree_both(t->left, u);
  tree_both(t->right, NULL);
  free(t);
}
// end::source[]
