// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 18: a tree, two links: `t->left->right->value`
// Pre-registered from record 0073 item 18 (S13), before any run; verifies in both modes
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
  if (t->left != NULL && t->left->right != NULL) {
    t->left->right->value = 7;
  }
}
