#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>
struct node { CERASTES_OWNING struct node *next; int value; };
void touch(struct node *h)
    CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h))
    CERASTES_ENSURES(h == NULL || cerastes_owns_block(h))
{ }
struct node *f(struct node *h, int *k, struct node *z)
    CERASTES_REQUIRES(cerastes_owns_block(k))
    CERASTES_REQUIRES(h != NULL && cerastes_owns_block(h))
    CERASTES_REQUIRES(z == NULL || cerastes_owns_block(z))
    CERASTES_ENSURES(z == NULL || cerastes_owns_block(z))
    CERASTES_ENSURES(r, r != NULL && cerastes_owns_block(r))
{
  touch(h); touch(z);
  free(k);
  return h;
}
