#include <cerastes.h>
#include <stdlib.h>
struct tree { CERASTES_OWNING struct tree *left; CERASTES_OWNING struct tree *right; int value; };
void drop_leaf(struct tree *t)
    CERASTES_REQUIRES((t == NULL || cerastes_owns_block(t)) && t != NULL)
    CERASTES_ENSURES((t == NULL || cerastes_owns_block(t)) && t != NULL)
{
  if (t->left != NULL && t->left->left == NULL && t->left->right == NULL) {
    free(t->left);
    t->left = NULL;
  }
}
