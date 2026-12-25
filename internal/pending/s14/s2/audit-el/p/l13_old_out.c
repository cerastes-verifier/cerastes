#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>
struct node { CERASTES_OWNING struct node *next; int value; };
void touch(struct node *h)
    CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h))
    CERASTES_ENSURES(h == NULL || cerastes_owns_block(h))
{ }
int f(struct node *h, int *out)
    CERASTES_REQUIRES(cerastes_owns_block(out))
    CERASTES_ENSURES(cerastes_owns_block(out))
    CERASTES_ENSURES(*out == cerastes_old(*out) + 1)
    CERASTES_REQUIRES(*out < 100)
    CERASTES_REQUIRES(h != NULL && cerastes_owns_block(h))
    CERASTES_ENSURES(h != NULL && cerastes_owns_block(h))
    CERASTES_ENSURES(r, r == *out)
{
  touch(h);
  *out += 1;
  return *out;
}
