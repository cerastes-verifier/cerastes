// expect: error leak @ L25
// mode: c23, c++20
// twin: tests/memory/own_deep_rotate_right.c
// Pins: the rotation without `l->right = t`: the old root is still open and not below the result: it is not folded away, it is a leak
// Pre-registered from record 0073 item 17 (S13), before any run; 1 error(s): `leak` at the marked line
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
  return l;
}  // <- here
