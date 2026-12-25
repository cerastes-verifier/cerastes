#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

void f([[maybe_unused]] struct tree *t, [[maybe_unused]] struct tree *a, [[maybe_unused]] struct tree *b)
    CERASTES_REQUIRES(t != NULL && cerastes_owns_block(t) && t->left == a && a != NULL && t->right == b && b != NULL)
    CERASTES_ENSURES(a != NULL && cerastes_owns_block(a) && t != NULL && cerastes_owns_block(t) && b != NULL && cerastes_owns_block(b))
{
  CERASTES_FOLD(cerastes_owns_block(t));
}
