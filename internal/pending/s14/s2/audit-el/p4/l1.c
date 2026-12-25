#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
int has(struct node *h, int k)
    CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h))
    CERASTES_ENSURES(h == NULL || cerastes_owns_block(h))
{ return k > 3; }
void f(struct node *h, int n)
    CERASTES_REQUIRES(h != NULL && cerastes_owns_block(h))
    CERASTES_ENSURES(h != NULL && cerastes_owns_block(h))
{
  has(h, 3);
  int i = 0;
  CERASTES_INVARIANT(0 <= i)
  CERASTES_DECREASES(n - i)
  while (i < n) { if (i == 4) { return; } i++; }
  has(h, 5);
}
