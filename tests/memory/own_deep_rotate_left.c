// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 17: the left rotation, the mirror of own_deep_rotate_right.c: the nested link is the second member
// Pre-registered from record 0073 item 17 (S13), before any run; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

struct tree *rotate_left(struct tree *t)
    CERASTES_REQUIRES((t == NULL || cerastes_owns_block(t)) && t != NULL)
    CERASTES_ENSURES(r, (r == NULL || cerastes_owns_block(r)) && r != NULL)
{
  struct tree *r = t->right;
  if (r == NULL) {
    return t;
  }
  t->right = r->left;
  r->left = t;
  return r;
}
