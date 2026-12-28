#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

int f(struct node *n, int have)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int k = 0;
  if (n->next == NULL) {
    return 0;
  }
  int v = (k = 1, k && n->next->value > 0);
  return v + have;
}
