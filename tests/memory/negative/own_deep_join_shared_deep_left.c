// expect: error permission @ L33
// mode: c23, c++20
// twin: tests/memory/own_deep_join.c
// Pins: 0073 item 17 (C1), the other member order: `x` under `t->right` and, a level lower, under `t->left->left`
// Pre-registered from record 0073 item 17 (S13), before any run; 1 error(s): `permission` at the marked line
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

struct tree *join(struct tree *x)
    CERASTES_REQUIRES((x == NULL || cerastes_owns_block(x)) && x != NULL)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{
  struct tree *t = (struct tree *)malloc(sizeof(struct tree));
  if (t == NULL) {
    abort();
  }
  struct tree *y = (struct tree *)malloc(sizeof(struct tree));
  if (y == NULL) {
    abort();
  }
  y->left = x;
  y->right = NULL;
  y->value = 1;
  t->left = y;
  t->right = x;
  t->value = 2;
  return t;  // <- here
}
