#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };

void bump(int *q, int n)
    CERASTES_REQUIRES(cerastes_owns_range(q, n) && 1 <= n)
    CERASTES_ENSURES(cerastes_owns_range(q, n) && q[n - 1] == 9)
{
  q[n - 1] = 9;
}
void clear_last(struct node **q, int n)
    CERASTES_REQUIRES(cerastes_owns_range(q, n) && 1 <= n)
    CERASTES_ENSURES(cerastes_owns_range(q, n) && q[n - 1] == NULL)
{
  q[n - 1] = NULL;
}

void f(struct node *h)
    CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h))
    CERASTES_ENSURES(h == NULL || cerastes_owns_block(h))
{
  if (h == NULL) { return; }
  h->value = 5;
  struct node *n = h;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    n->value = 7;
    if (n->value == 7) { break; }
    n = n->next;
  }
  CERASTES_CHECK(h->value == 5);
}
