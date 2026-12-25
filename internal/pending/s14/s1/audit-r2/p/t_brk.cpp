#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; bool flag; };
bool more(int k) CERASTES_ENSURES(true);
CERASTES_PURE bool pmore(int k) { return k > 3; }
void f(struct node *h, int k)
    CERASTES_REQUIRES(h != NULL && (h == NULL || cerastes_owns_block(h)))
    CERASTES_ENSURES(h == NULL || cerastes_owns_block(h))
{
  struct node *c = h;
  bool b = true;
  CERASTES_INVARIANT((c == NULL || cerastes_owns_block(c)))
  for (;;) { if (!b) break; if (c != NULL) c = c->next; b = false; }
}
