#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>
struct node { CERASTES_OWNING struct node *next; int value; };
void touch(struct node *h)
    CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h))
    CERASTES_ENSURES(h == NULL || cerastes_owns_block(h))
{ }
int f(node *h, int n)
    CERASTES_REQUIRES(h != nullptr && cerastes_owns_block(h))
    CERASTES_ENSURES(h != nullptr && cerastes_owns_block(h))
{
  touch(h);
  int i = 0;
  CERASTES_INVARIANT(0 <= i)
  CERASTES_DECREASES(n - i)
  for (; i < n; ++i) { if (i == 5) return i; }
  return h->value;
}
