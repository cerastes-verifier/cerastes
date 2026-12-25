#include <cerastes.h>
#include <stdlib.h>
struct node {
  CERASTES_OWNING struct node *next;
  int value;
};
int f(struct node *t, int k)
    CERASTES_REQUIRES((t == NULL || cerastes_owns_block(t)) && 0 <= k && k <= 10)
    CERASTES_ENSURES(t == NULL || cerastes_owns_block(t))
{
  CERASTES_INVARIANT((t == NULL || cerastes_owns_block(t)) && 0 <= k && k <= 10)
  CERASTES_DECREASES(10 - k)
  while (k < 10) {
    struct node *u = NULL;
    if (t != NULL) {
      u = t->next;
      CERASTES_INVARIANT(u == NULL || cerastes_owns_block(u))
      while (u != NULL) {
        if (u->value == 5) {
          break;
        }
        u = u->next;
      }
    }
    int z = u != NULL ? 1 : 0;
    if (z == 1) {
      return 2;
    }
    if (t != NULL) {
      t = t->next;
    }
    k++;
  }
  return 0;
}
