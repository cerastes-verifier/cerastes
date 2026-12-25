#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

struct tree *f(struct tree *t)
    CERASTES_REQUIRES(t != NULL && cerastes_owns_block(t))
    CERASTES_ENSURES(r, r != NULL && cerastes_owns_block(r))
    CERASTES_ENSURES(1 == 2)
{
  struct tree *l = t->left;
  if (l == NULL) {
    abort();
  }
  t->left = l->right;
  l->right = NULL;
  CERASTES_FOLD(cerastes_owns_block(t));
  l->right = t;
  CERASTES_FOLD(cerastes_owns_block(l));
  return l;
}
