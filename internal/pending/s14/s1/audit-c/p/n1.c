#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
#define OWN(p) (p == NULL || cerastes_owns_block(p))
struct holder { CERASTES_OWNING struct node *head; int n; };
int a(struct node *h) CERASTES_REQUIRES(OWN(h)) CERASTES_ENSURES(OWN(h)) /* right program: the step reads the advanced cursor behind a null test */
{
  struct node *c;
  int s = 0;
  CERASTES_INVARIANT(OWN(c))
  for (c = h; c != NULL; c = c->next, s = c != NULL ? c->value : 0) { }
  return s;
}
