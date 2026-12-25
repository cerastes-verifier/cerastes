#include <cerastes.h>
#include <stdlib.h>
#define OWN(p) (p == NULL || cerastes_owns_block(p))
struct sub { CERASTES_OWNING struct sub *next; int value; };
struct node { CERASTES_OWNING struct node *next; CERASTES_OWNING struct sub *sub; int value; };
void a(struct node *h) CERASTES_REQUIRES(OWN(h)) CERASTES_ENSURES(OWN(h)) /* ok */
{
  struct node *c = h;
  CERASTES_INVARIANT(OWN(c))
  while (c != NULL && c->sub != NULL && c->sub->value != 3) { c = c->next; }
}
void b(struct node *h) CERASTES_REQUIRES(OWN(h)) CERASTES_ENSURES(OWN(h)) /* F: null sub */
{
  struct node *c = h;
  CERASTES_INVARIANT(OWN(c))
  while (c != NULL && c->sub->value != 3) { c = c->next; }
}
