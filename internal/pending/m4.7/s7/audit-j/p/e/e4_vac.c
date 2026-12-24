#include "j.h"
int g(struct on *o)
    CERASTES_REQUIRES(o == NULL || cerastes_owns_block(o))
{
  int t = 0;
  CERASTES_INVARIANT((o == NULL || cerastes_owns_block(o)) && 0 <= t && t <= 1)
  while (o != NULL) {
    struct node *x = NULL;
    CERASTES_FOLD(nodes(x));
    if (o->next != NULL && o->next->next != NULL) {
      o->next->next->value = 9;
    }
    int i = 0;
    CERASTES_INVARIANT(nodes(x) && 0 <= i && i <= 2 && nodes_count(x) == i)
    CERASTES_DECREASES(2 - i)
    while (i < 2) {
      push(&x, i);
      ++i;
      CERASTES_CHECK(1 == 2);
    }
    CERASTES_CHECK(1 == 2);
    if (o->next != NULL && o->next->next != NULL) {
      t = o->next->next->value == 9;
      CERASTES_CHECK(1 == 2);
    }
    dispose_ref(&x);
    struct on *next = o->next;
    free(o);
    o = next;
    CERASTES_CHECK(1 == 2);
  }
  return t;
}
int main(void)
{
  struct on *a = mk3();
  int r = g(a);
  return r == 0 ? 0 : 1;
}
