// expect: error permission @ L32
// mode: c23, c++20
// twin: tests/long/memory/own_deep_rotate_left_right.c
// timeout: 360
// Pins: the double rotation that puts one node under both links of the new root: the sibling row
// Pre-registered from record 0073 item 17 (S13), before any run; 1 error(s): `permission` at the marked line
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
  m->right = l;
  return m;  // <- here
}
