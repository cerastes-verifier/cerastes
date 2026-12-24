#include <cerastes.h>
#include <stdlib.h>
struct tree { CERASTES_OWNING struct tree *left; CERASTES_OWNING struct tree *right; int value; };
int left_right(struct tree *t)
    CERASTES_REQUIRES((t == NULL || cerastes_owns_block(t)) && t != NULL)
    CERASTES_ENSURES(r, t == NULL || cerastes_owns_block(t))
{
  if (t->left != NULL && t->left->right != NULL) {
    t->left->right->value = 7;
    return t->left->value;
  }
  return 0;
}
