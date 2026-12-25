#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
#define OWN(p) (p == NULL || cerastes_owns_block(p))
struct holder { CERASTES_OWNING struct node *head; int n; };
int a(struct node *h, int k) CERASTES_REQUIRES(h != NULL && OWN(h)) CERASTES_ENSURES(r, OWN(h) && r == k) /* F: postcondition, landing out of a walk inside do-once, value from the open node */
{
  struct node *c = h;
  CERASTES_INVARIANT(OWN(c) && c != NULL)
  while (c->next != NULL) {
    do { if (c->value == 2) return c->value; if (c->value == 3) break; } while (0);
    c = c->next;
  }
  c->value = k;
  return c->value;
}
struct node *b(struct node *h) CERASTES_REQUIRES(h != NULL && OWN(h)) CERASTES_ENSURES(r, OWN(r)) /* F: hands back the last node, the rest leaks */
{
  struct node *c = h;
  CERASTES_INVARIANT(OWN(c) && c != NULL)
  while (c->next != NULL) c = c->next;
  return c;
}
struct node *d(struct node *h) CERASTES_REQUIRES(h != NULL && OWN(h)) CERASTES_ENSURES(r, OWN(r)) /* F: the tail is taken off and handed back, the rest leaks */
{
  struct node *c = h;
  CERASTES_INVARIANT(OWN(c) && c != NULL)
  while (c->next != NULL && c->value != 3) c = c->next;
  struct node *t = c->next;
  c->next = NULL;
  return t;
}
void e(struct node *h) CERASTES_REQUIRES(h != NULL && OWN(h)) CERASTES_ENSURES(OWN(h)) /* F: the tail is cut off and leaks */
{
  struct node *c = h;
  CERASTES_INVARIANT(OWN(c) && c != NULL)
  while (c->next != NULL && c->value != 3) c = c->next;
  c->next = NULL;
}
