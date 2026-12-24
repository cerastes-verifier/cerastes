// expect: error permission @ L28
// mode: c23, c++20
// twin: tests/memory/own_deep_tree_swap_below.c
// Pins: both members of the second node point to one subtree (`l->right` was null): the sibling row of the nested level
// Pre-registered from record 0073 item 17 (S13), before any run; 1 error(s): `permission` at the marked line
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

int swap_below_left(struct tree *t)
    CERASTES_REQUIRES((t == NULL || cerastes_owns_block(t)) && t != NULL)
    CERASTES_ENSURES(r, t == NULL || cerastes_owns_block(t))
{
  struct tree *l = t->left;
  if (l == NULL) {
    return 0;
  }
  struct tree *x = l->right;
  if (x != NULL) {
    return 0;
  }
  l->right = l->left;
  return 1;  // <- here
}
