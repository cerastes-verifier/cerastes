#include <cerastes.h>
#include <stdlib.h>
struct tree { CERASTES_OWNING struct tree *left; CERASTES_OWNING struct tree *right; int value; };
struct tree *rotate_left_right(struct tree *t)
    CERASTES_REQUIRES((t == NULL || cerastes_owns_block(t)) && t != NULL)
    CERASTES_ENSURES(r, (r == NULL || cerastes_owns_block(r)) && r != NULL)
{
  struct tree *l = t->left;
  if (l == NULL) { return t; }
  struct tree *m = l->right;
  if (m == NULL) { CERASTES_FOLD(cerastes_owns_block(l)); return t; }
  l->right = m->left;
  t->left = m->right;
  CERASTES_FOLD(cerastes_owns_block(l));
  CERASTES_FOLD(cerastes_owns_block(t));
  m->left = l;
  m->right = t;
  return m;
}
