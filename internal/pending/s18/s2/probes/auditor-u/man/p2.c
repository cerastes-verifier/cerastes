#include <cerastes.h>
#include <stdlib.h>
struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};
int flags(struct tree *t, int a, int b, int c, int d, int e, int f)
    CERASTES_REQUIRES((t == NULL || cerastes_owns_block(t)) && t != NULL)
    CERASTES_ENSURES(r, t == NULL || cerastes_owns_block(t))
{
  if (t->left == NULL || t->right == NULL || t->left->left == NULL || t->right->right == NULL) {
    return 0;
  }
  int v = a && t->left->left->value > 0;
  v = b && t->right->right->value > 0;
  v = c && t->left->left->value > 1;
  v = d && t->right->right->value > 1;
  t->value = e && t->left->value > 1;
  t->left->value = f ? t->right->value : 3;
  return v;
}
