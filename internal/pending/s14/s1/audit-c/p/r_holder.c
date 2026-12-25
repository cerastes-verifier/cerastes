#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
#define OWN(p) (p == NULL || cerastes_owns_block(p))
struct holder { CERASTES_OWNING struct node *head; int n; };
void r20_holder_chain(struct holder *s, struct node *h) CERASTES_REQUIRES(cerastes_owns(*s) && OWN(s->head) && OWN(h) && h != NULL && s->head != NULL) CERASTES_ENSURES(cerastes_owns(*s) && OWN(s->head) && OWN(h))
{
  struct node *c = h;
  CERASTES_INVARIANT(cerastes_owns(*s) && OWN(c) && c != NULL && s->head != NULL)
  while (c->next != NULL && c->value != s->head->value) { c = c->next; }
}
