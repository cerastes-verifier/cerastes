// expect: verified
// expect: native-ok
// mode: c23, c++20
// timeout: 360
// Pins: 0073 item 17: the double rotation of a tree with no written fold: three nodes open at the return (about 80 s alone)
// Pre-registered from record 0073 item 17 (S13), before any run; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

struct tree *rotate_left_right(struct tree *t)
    CERASTES_REQUIRES((t == NULL || cerastes_owns_block(t)) && t != NULL)
    CERASTES_ENSURES(r, (r == NULL || cerastes_owns_block(r)) && r != NULL)
{
  struct tree *l = t->left;
  if (l == NULL) {
    return t;
  }
  struct tree *m = l->right;
  if (m == NULL) {
    return t;
  }
  l->right = m->left;
  t->left = m->right;
  m->left = l;
  m->right = t;
  return m;
}
