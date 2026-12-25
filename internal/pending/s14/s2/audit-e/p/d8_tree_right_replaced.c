#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

void f(struct tree *t)
    CERASTES_REQUIRES(t != NULL && cerastes_owns_block(t))
    CERASTES_ENSURES(t != NULL && cerastes_owns_block(t))
{
  t->right = NULL;
  CERASTES_FOLD(cerastes_owns_block(t));
}
