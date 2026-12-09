// expect: error uninitialized @ L26
// expect: error permission @ L26
// expect: error permission @ L26
// mode: c23, c++20
// twin: tests/memory/own_tree_leaf.c
// Pins: 0073 item 8 (the link `left`'s rows): the leaf's `left` is never written, so at the return, where the site over the result closes over `r->left`, the link's flag row fails (`uninitialized`) and two `permission` rows fail beside it: the separation row of the tree instance against the block site ("promises the tree `r->left` owns on return, but it may share a block with a block site of the `ensures`") and the fold on demand's whole-allocation row ("returns without owning the whole allocation `r->left` points to")
// Pre-registered from record 0073 item 8 by the pattern of own_list_push_next_unset.c, before any run; UNSURE: whether the `permission` row is reported beside `uninitialized` (the list twin reports both) First-run correction (question 160): the build reports `uninitialized` and two `permission` errors at the return: "promises the tree `r->left` owns on return, but it may share a block with a block site of the `ensures`" (the separation row) and "returns without owning the whole allocation `r->left` points to" (the fold on demand's row); a second `permission` expect line was added, so every L-number moved by one.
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
  t->right = NULL;
  t->value = value;
  return t;  // <- here
}
