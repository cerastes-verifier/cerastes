#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; CERASTES_OWNING int *data; int value; };
#define OWN(p) (p == NULL || cerastes_owns_block(p))
bool eat(int *q) CERASTES_REQUIRES(q == NULL || cerastes_owns_block(q)) { free(q); return true; }
void a(struct node *h) CERASTES_REQUIRES(h != NULL && OWN(h)) CERASTES_ENSURES(OWN(h)) /* F: payload freed, left by the test */
{
  struct node *c = h;
  CERASTES_INVARIANT(OWN(c) && c != NULL)
  while (eat(c->data) && c->next != NULL) { c = c->next; }
}
void b(struct node *h) CERASTES_REQUIRES(h != NULL && OWN(h)) CERASTES_ENSURES(OWN(h)) /* F: payload freed in the step */
{
  struct node *c;
  CERASTES_INVARIANT(OWN(c) && c != NULL)
  for (c = h; c->next != NULL; free(c->data), c = c->next) { }
}
