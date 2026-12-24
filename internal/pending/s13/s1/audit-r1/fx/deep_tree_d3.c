#include <cerastes.h>
#include <stdlib.h>
struct tree { CERASTES_OWNING struct tree *left; CERASTES_OWNING struct tree *right; int value; };
void third(struct tree *t)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
    CERASTES_ENSURES(t == NULL || cerastes_owns_block(t))
{
  if (t == NULL) { return; }
  struct tree *l = t->left;
  if (l == NULL) { return; }
  struct tree *m = l->right;
  if (m == NULL) { return; }
  m->value = 1;
}
