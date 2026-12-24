// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 17: the right rotation of a binary tree with no written fold: two nodes open at the return, the old root now below the new one
// Pre-registered from record 0073 item 17 (S13), before any run; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

struct tree *rotate_right(struct tree *t)
    CERASTES_REQUIRES((t == NULL || cerastes_owns_block(t)) && t != NULL)
    CERASTES_ENSURES(r, (r == NULL || cerastes_owns_block(r)) && r != NULL)
{
  struct tree *l = t->left;
  if (l == NULL) {
    return t;
  }
  t->left = l->right;
  l->right = t;
  return l;
}
