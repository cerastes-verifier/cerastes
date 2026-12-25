#include <cerastes.h>
#include <stdlib.h>
struct node {
  CERASTES_OWNING struct node *next;
  int value;
};
int f(struct node *t, int k)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
    CERASTES_ENSURES(t == NULL || cerastes_owns_block(t))
{
  int r = 0;
  CERASTES_INVARIANT(t == NULL || cerastes_owns_block(t))
  while (t != NULL) {
    int i = 0;
    CERASTES_INVARIANT(t != NULL && cerastes_owns_block(t) && 0 <= i && i <= 3)
    CERASTES_DECREASES(3 - i)
    while (i < 3) {
      struct node *u = t->next;
      CERASTES_INVARIANT(u == NULL || cerastes_owns_block(u))
      while (u != NULL) {
        if (u->value == 5) {
          break;
        }
        u = u->next;
      }
      if (u != NULL) {
        return 4;
      }
      i++;
    }
    t = t->next;
  }
  return r;
}
