#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
#define OWN(p) (p == NULL || cerastes_owns_block(p))
struct holder { CERASTES_OWNING struct node *head; int n; };
int a(void) /* F: link never set */
{
  struct node *h = (struct node *)malloc(sizeof(struct node));
  if (h == NULL) return 0;
  h->value = 3;
  struct node *c = h;
  CERASTES_INVARIANT(OWN(c) && c != NULL)
  while (c->next != NULL) { c = c->next; }
  free(h);
  return 0;
}
int b(struct node *h) CERASTES_REQUIRES(h != NULL && OWN(h)) CERASTES_ENSURES(OWN(h)) /* F: chain, first link null */
{
  struct node *c = h;
  CERASTES_INVARIANT(OWN(c) && c != NULL)
  while (c->next->value != 3) { c = c->next; }
  return 0;
}
int d(struct node *h) CERASTES_REQUIRES(h != NULL && OWN(h)) CERASTES_ENSURES(OWN(h)) /* F: chain of two, second null */
{
  struct node *c = h;
  CERASTES_INVARIANT(OWN(c) && c != NULL)
  while (c->next != NULL && c->next->next->value != 3) { c = c->next; }
  return 0;
}
int e(struct node *h) CERASTES_REQUIRES(h != NULL && OWN(h)) CERASTES_ENSURES(OWN(h)) /* ok */
{
  struct node *c = h;
  CERASTES_INVARIANT(OWN(c) && c != NULL)
  while (c->next != NULL && c->next->next != NULL && c->next->next->value != 3) { c = c->next; }
  return c->value;
}
