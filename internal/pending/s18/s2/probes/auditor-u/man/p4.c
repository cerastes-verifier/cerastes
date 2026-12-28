#include <cerastes.h>
#include <stdlib.h>
struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};
int flags(struct tree *t, int a)
    CERASTES_REQUIRES((t == NULL || cerastes_owns_block(t)) && t != NULL)
    CERASTES_ENSURES(r, t == NULL || cerastes_owns_block(t))
{
  if (t->left == NULL || t->right == NULL) {
    return 0;
  }
  int v = a && t->left->value > 0;
  v = a && t->right->value > 0;
  v = a && t->left->value > 1;
  v = a && t->right->value > 1;
  v = a && t->left->value > 2;
  v = a && t->right->value > 2;
  return v;
}
