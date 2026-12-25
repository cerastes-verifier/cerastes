#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>
struct node { CERASTES_OWNING struct node *next; int value; };
void touch(struct node *h)
    CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h))
    CERASTES_ENSURES(h == NULL || cerastes_owns_block(h))
{ }
bool has(struct node *h, int k)
    CERASTES_REQUIRES(h != NULL && cerastes_owns_block(h))
    CERASTES_ENSURES(h != NULL && cerastes_owns_block(h))
{
  struct node *n = h;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    if (n->value == k) { return true; }
    n = n->next;
  }
  return false;
}
int two(struct node *h, struct node *g)
    CERASTES_REQUIRES(h != NULL && cerastes_owns_block(h))
    CERASTES_ENSURES(h != NULL && cerastes_owns_block(h))
    CERASTES_REQUIRES(g != NULL && cerastes_owns_block(g))
    CERASTES_ENSURES(g != NULL && cerastes_owns_block(g))
{
  bool a = has(h, 3);
  bool b = has(g, 4);
  if (a && b) { return 2; }
  return a || b;
}
