#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

bool nodes_any_below(struct node *n, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && 0 <= k && k <= 10)
    CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    int v = n->value;
    int i = 0;
    CERASTES_INVARIANT(0 <= i && i <= k)
    CERASTES_DECREASES(k - i)
    while (i < k) {
      if (v == i) {
        return true;
      }
      i++;
    }
    n = n->next;
  }
  return false;
}
