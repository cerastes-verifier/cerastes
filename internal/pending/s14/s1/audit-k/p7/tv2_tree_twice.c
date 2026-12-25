#include <cerastes.h>
#include <stdlib.h>
struct tree { CERASTES_OWNING struct tree *left; CERASTES_OWNING struct tree *right; int value; };

struct tree *f(struct tree *r)
    CERASTES_REQUIRES(r != NULL && (r == NULL || cerastes_owns_block(r)))
    CERASTES_ENSURES(q, (r == NULL || cerastes_owns_block(r)) && (q == NULL || cerastes_owns_block(q)))
{
  struct tree *t = r;
  CERASTES_INVARIANT(t == NULL || cerastes_owns_block(t))
  while (t != NULL) {
    if (t->value == 0) {
      break;
    }
    t = t->left;
  }
  return t;
}
