// expect: error permission @ L22
// mode: c23, c++20
// twin: tests/memory/own_via_free_leaf.c
// Pins: 0073 item 18: the freed link is not cleared: the return's hand-over meets a dangling link
// Pre-registered from record 0073 item 18 (S13), before any run; 1 error(s): `permission` at the marked line
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

void drop_leaf(struct tree *t)
    CERASTES_REQUIRES((t == NULL || cerastes_owns_block(t)) && t != NULL)
    CERASTES_ENSURES(t == NULL || cerastes_owns_block(t))
{
  if (t->left != NULL && t->left->left == NULL && t->left->right == NULL) {
    free(t->left);
  }
}  // <- here
