#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>
struct node { CERASTES_OWNING struct node *next; int value; };
void touch(struct node *h)
    CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h))
    CERASTES_ENSURES(h == NULL || cerastes_owns_block(h))
{ }
CERASTES_PURE int twice(int x) CERASTES_REQUIRES(x > -1000 && x < 1000) { return 2 * x; }
int f(struct node *h, int k)
    CERASTES_REQUIRES(h != NULL && cerastes_owns_block(h))
    CERASTES_ENSURES(h != NULL && cerastes_owns_block(h))
    CERASTES_REQUIRES(k > 0 && k < 10)
    CERASTES_ENSURES(r, r == twice(k))
{
  touch(h);
  return twice(k);
}
