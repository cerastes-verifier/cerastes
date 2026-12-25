#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>
struct node { CERASTES_OWNING struct node *next; int value; };
void touch(struct node *h)
    CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h))
    CERASTES_ENSURES(h == NULL || cerastes_owns_block(h))
{ }
int f(struct node *h)
    CERASTES_REQUIRES(h != NULL && cerastes_owns_block(h))
    CERASTES_ENSURES(h != NULL && cerastes_owns_block(h))
    CERASTES_REQUIRES(h->value < 100 && h->value > -100)
    CERASTES_ENSURES(r, h->value == cerastes_old(h->value) + 1 && r == h->value * 2)
{
  h->value++;
  int k = h->value * 2;
  return k;
}
