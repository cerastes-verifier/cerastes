// expect: error null-dereference @ L20
// mode: c23, c++20
// twin: tests/memory/own_via_tree.c
// Pins: 0073 item 18: the test reads the other link of the same node (`t->left->left`), so `t->left->right` may be null
// Pre-registered from record 0073 item 18 (S13), before any run; 1 error(s): `null-dereference` at the marked line
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

void set_left_right(struct tree *t)
    CERASTES_REQUIRES((t == NULL || cerastes_owns_block(t)) && t != NULL)
    CERASTES_ENSURES(t == NULL || cerastes_owns_block(t))
{
  if (t->left != NULL && t->left->left != NULL) {
    t->left->right->value = 7;  // <- here
  }
}
