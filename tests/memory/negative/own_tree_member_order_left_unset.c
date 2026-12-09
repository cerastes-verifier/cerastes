// expect: error uninitialized @ L28
// expect: error permission @ L28
// expect: error permission @ L28
// mode: c23, c++20
// twin: tests/memory/own_tree_member_order.c
// Pins: 0073 items 1 and 8 (any declaration order): the same rows as own_tree_leaf_left_unset.c (the flag row and the two `permission` rows of the site's closure) with the members declared `value`, `right`, `left`: the rows follow the members, whatever their order
// Pre-registered from record 0073 items 1 and 8, before any run; UNSURE: as own_tree_leaf_left_unset.c First-run correction (question 160): the build reports `uninitialized` and two `permission` errors at the return: "promises the tree `r->left` owns on return, but it may share a block with a block site of the `ensures`" (the separation row) and "returns without owning the whole allocation `r->left` points to" (the fold on demand's row); a second `permission` expect line was added, so every L-number moved by one.
#include <cerastes.h>
#include <stdlib.h>

struct tree;

struct tree {
  int value;
  CERASTES_OWNING struct tree *right;
  CERASTES_OWNING struct tree *left;
};

struct tree *tree_leaf(int value)
    CERASTES_ENSURES(r, cerastes_owns_block(r) && r->left == NULL && r->right == NULL)
{
  struct tree *t = (struct tree *)malloc(sizeof(struct tree));
  if (t == NULL) {
    abort();
  }
  t->right = NULL;
  t->value = value;
  return t;  // <- here
}
