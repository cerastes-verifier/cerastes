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
  struct node *m = n->next;
  if (m == NULL) {
    return 0;
  }
  int v = have && n->next->value > 0;
  CERASTES_FOLD(cerastes_owns_block(m));
  return v;
}
