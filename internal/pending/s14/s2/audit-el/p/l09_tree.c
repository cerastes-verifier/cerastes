#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>
struct tree { int v; CERASTES_OWNING struct tree *l; CERASTES_OWNING struct tree *r; };
void look(struct tree *t)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
    CERASTES_ENSURES(t == NULL || cerastes_owns_block(t))
{ }
int f(struct tree *t, int k)
    CERASTES_REQUIRES(t != NULL && cerastes_owns_block(t))
    CERASTES_ENSURES(t != NULL && cerastes_owns_block(t))
{
  look(t);
  struct tree *c = t;
CERASTES_INVARIANT(c == NULL || cerastes_owns_block(c))
  while (c != NULL) {
    if (c->v == k) { return 1; }
    c = k < c->v ? c->l : c->r;
  }
  return 0;
}
