#include <cerastes.h>
#include <stdlib.h>
struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};
int one(struct tree *t, int have)
    CERASTES_REQUIRES((t == NULL || cerastes_owns_block(t)) && t != NULL)
    CERASTES_ENSURES(r, t == NULL || cerastes_owns_block(t))
{
  if (t->left == NULL || t->right == NULL) {
    return 0;
  }
  int v = have && t->left->value > 0;
  v = have && t->right->value > 0;
  v = have && t->left->value > 1;
  return v;
}
