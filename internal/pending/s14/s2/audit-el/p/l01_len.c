#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>
struct node { CERASTES_OWNING struct node *next; int value; };
void touch(struct node *h)
    CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h))
    CERASTES_ENSURES(h == NULL || cerastes_owns_block(h))
{ }
int length(struct node *h)
    CERASTES_REQUIRES(h != NULL && cerastes_owns_block(h))
    CERASTES_ENSURES(h != NULL && cerastes_owns_block(h))
{
  touch(h);
  int n = 0;
  struct node *c = h;
  CERASTES_INVARIANT(c == NULL || cerastes_owns_block(c))
  CERASTES_INVARIANT(0 <= n && n <= 100)
  while (c != NULL) {
    if (n == 100) { return n; }
    n++;
    c = c->next;
  }
  return n;
}
