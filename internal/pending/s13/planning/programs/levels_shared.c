#include <cerastes.h>
#include <stdlib.h>
struct tree { CERASTES_OWNING struct tree *left; CERASTES_OWNING struct tree *right; int value; };
struct tree *join(struct tree *x)
    CERASTES_REQUIRES((x == NULL || cerastes_owns_block(x)) && x != NULL)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{
  struct tree *t = (struct tree *)malloc(sizeof(struct tree));
  if (t == NULL) { abort(); }
  struct tree *y = (struct tree *)malloc(sizeof(struct tree));
  if (y == NULL) { abort(); }
  y->left = x; y->right = NULL; y->value = 1;
  t->left = x; t->right = y; t->value = 2;
  return t;
}
