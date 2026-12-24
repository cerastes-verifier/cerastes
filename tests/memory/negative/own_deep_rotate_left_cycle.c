// expect: error permission @ L28
// mode: c23, c++20
// twin: tests/memory/own_deep_rotate_left.c
// Pins: the left rotation that leaves `t->right` pointing at `r` while `r->left` points at `t`: a cycle of two, which no finite depth closes: the held row at the last level
// Pre-registered from record 0073 item 17 (S13), before any run; 1 error(s): `permission` at the marked line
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
  struct tree *x = r->left;
  if (x != NULL) {
    return t;
  }
  r->left = t;
  return r;  // <- here
}
