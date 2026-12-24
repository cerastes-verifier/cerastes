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
      t = o->next->next->value == 1;
    }
    int i = 0;
    CERASTES_INVARIANT(nodes(x) && 0 <= i && i <= 2 && nodes_count(x) == i)
    CERASTES_DECREASES(2 - i)
    while (i < 2) {
      push(&x, i);
      ++i;
    }
    if (t == 1) {
      dispose_ref(&x);
      struct on *n2 = o->next;
      free(o);
      o = n2;
      continue;
    }
    if (o->next != NULL && o->next->next != NULL) {
      t = o->next->next->value == 9;
    }
    dispose_ref(&x);
    struct on *next = o->next;
    free(o);
    o = next;
  }
  return t;
}
int main(void)
{
  struct on *a = mk3();
  int r = g(a);
  return r == 0 ? 0 : 1;
}
