#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>
struct node { CERASTES_OWNING struct node *next; int value; };
void touch(struct node *h)
    CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h))
    CERASTES_ENSURES(h == NULL || cerastes_owns_block(h))
{ }
int f(struct node *h, struct node *g)
    CERASTES_REQUIRES(h != NULL && cerastes_owns_block(h))
    CERASTES_ENSURES(h != NULL && cerastes_owns_block(h))
    CERASTES_REQUIRES(g != NULL && cerastes_owns_block(g))
    CERASTES_ENSURES(g != NULL && cerastes_owns_block(g))
{
  struct node *a = h;
  h = g;
  g = a;
  touch(h);
  touch(g);
  return 3;
}
