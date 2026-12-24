#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>
struct nd { struct nd *next; struct nd **back; int v; };
CERASTES_PREDICATE bool nds(struct nd *n);
CERASTES_PREDICATE bool nds(struct nd *n) { return n == NULL || (cerastes_owns_block(n) && nds(n->next)); }
void nds_dispose(struct nd *n) CERASTES_REQUIRES(nds(n))
  CERASTES_DECREASES(nds(n))
{ CERASTES_UNFOLD(nds(n)); if (n != NULL) { struct nd *t = n->next; free(n); nds_dispose(t); } }
void f(struct nd **n)
    CERASTES_REQUIRES(cerastes_owns(*n) && nds(*n))
    CERASTES_ENSURES(cerastes_owns(*n) && nds(*n))
{
  struct nd *l = (struct nd *)malloc(sizeof(struct nd)); if (l == NULL) { abort(); }
  l->next = NULL; l->back = n; l->v = 0; CERASTES_FOLD(nds(NULL)); CERASTES_FOLD(nds(l));
  int i = 0;
  CERASTES_INVARIANT(nds(l) && 0 <= i && i <= 1)
  CERASTES_DECREASES(1 - i)
  while (i < 1) { CERASTES_UNFOLD(nds(l)); if (l != NULL) { struct nd **q = l->back; if (q != NULL) { struct nd *z = *q; } } CERASTES_FOLD(nds(l)); ++i; }
  nds_dispose(l);
}
int main(void) { return 0; }
