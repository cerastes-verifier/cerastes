// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 18: `free(t->left)` of a leaf: the link is passed to `free`, which takes a node, so the node is opened first
// Pre-registered from record 0073 item 18 (S13), before any run; verifies in both modes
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
    t->left = NULL;
  }
}
