// expect: error uninitialized @ L26
// expect: error permission @ L26
// expect: error permission @ L26
// mode: c23, c++20
// twin: tests/memory/own_tree_leaf.c
// Pins: 0073 item 8 (the link `right`'s rows, per link in member order): the leaf's `right` is never written while `left` is: at the return, where the site over the result closes over `r->right`, the second link's flag row (`uninitialized`) and two `permission` rows (the separation row against the block site and the fold on demand's whole-allocation row) fail
// Pre-registered from record 0073 item 8, before any run; UNSURE: as own_tree_leaf_left_unset.c First-run correction (question 160): the build reports `uninitialized` and two `permission` errors at the return: "promises the tree `r->right` owns on return, but it may share a block with a block site of the `ensures`" (the separation row) and "returns without owning the whole allocation `r->right` points to" (the fold on demand's row); a second `permission` expect line was added, so every L-number moved by one.
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

struct tree *tree_leaf(int value)
    CERASTES_ENSURES(r, cerastes_owns_block(r) && r->left == NULL && r->right == NULL)
{
  struct tree *t = (struct tree *)malloc(sizeof(struct tree));
  if (t == NULL) {
    abort();
  }
  t->left = NULL;
  t->value = value;
  return t;  // <- here
}
