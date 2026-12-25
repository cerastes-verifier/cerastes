#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>
struct node { CERASTES_OWNING struct node *next; int value; };
void touch(struct node *h)
    CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h))
    CERASTES_ENSURES(h == NULL || cerastes_owns_block(h))
{ }
CERASTES_PREDICATE bool all_pos(struct node *n)
{ return n == NULL || (cerastes_owns_block(n) && n->value >= 0 && all_pos(n->next)); }
int f(struct node *h, struct node *g)
    CERASTES_REQUIRES(h != NULL && cerastes_owns_block(h))
    CERASTES_ENSURES(h != NULL && cerastes_owns_block(h))
    CERASTES_REQUIRES(all_pos(g))
    CERASTES_ENSURES(all_pos(g))
{
  touch(h);
  struct node *c = g;
  CERASTES_INVARIANT(all_pos(c))
  CERASTES_KEEPS()
  while (c != NULL) {
    if (c->value == 3) { return 3; }
    c = c->next;
  }
  return 4;
}
