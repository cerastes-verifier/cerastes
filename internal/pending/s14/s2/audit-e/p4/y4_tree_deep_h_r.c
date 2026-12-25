#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

struct tree *f(struct tree *h)
    CERASTES_REQUIRES(cerastes_owns_block(h) && h->right != NULL)
    CERASTES_ENSURES(r, h != NULL && cerastes_owns_block(h) && r != NULL && cerastes_owns_block(r))
{
  struct tree *m = h->right;
  if (m->left == NULL) {
    abort();
  }
  return m->left;
}
