#include <cerastes.h>
#include <stdlib.h>
struct tree { CERASTES_OWNING struct tree *left; CERASTES_OWNING struct tree *right; int value; };

void f(struct tree *r)
    CERASTES_REQUIRES(r != NULL && (r == NULL || cerastes_owns_block(r)))
    CERASTES_ENSURES(r == NULL || cerastes_owns_block(r))
{
  r->value = 5;
  struct tree *t = r;
  CERASTES_INVARIANT(t == NULL || cerastes_owns_block(t))
  while (t != NULL) {
    t->value = 7;
    if (t->right != NULL) {
      t = t->right;
    } else {
      t = t->left;
    }
  }
  CERASTES_CHECK(r->value == 5);
}
