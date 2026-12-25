#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>
struct node { CERASTES_OWNING struct node *next; int value; };
void touch(struct node *h)
    CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h))
    CERASTES_ENSURES(h == NULL || cerastes_owns_block(h))
{ }
int f(int *buf, struct node *h, int n)
    CERASTES_REQUIRES(buf != NULL && cerastes_owns_block(buf))
    CERASTES_ENSURES(buf != NULL && cerastes_owns_block(buf))
    CERASTES_REQUIRES(h != NULL && cerastes_owns_block(h))
    CERASTES_ENSURES(h != NULL && cerastes_owns_block(h))
{
  touch(h);
  return n;
}
