#include "j.h"
int p(struct node **n, struct node **m, int k)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n) && cerastes_owns(*m) && nodes(*m) && nodes_count(*n) < 1000 && 0 <= k && k < 50)
    CERASTES_ENSURES(r, cerastes_owns(*n) && nodes(*n) && cerastes_owns(*m) && nodes(*m) && nodes_count(*n) <= cerastes_old_value(nodes_count(*n)) + k)
{
  struct on *o = mk3();
  if (o != NULL && o->next != NULL && o->next->next != NULL) {
    o->next->next->value = 5;
  }
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*n) && nodes(*n) && 0 <= i && i <= k && nodes_count(*n) == cerastes_old_value(nodes_count(*n)) + i)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    push(n, i);
    ++i;
    CERASTES_CHECK(1 == 2);
  }
  CERASTES_CHECK(1 == 2);
  if (o != NULL && o->next != NULL && o->next->next != NULL) {
    CERASTES_CHECK(o->next->next->value == 5);
    CERASTES_CHECK(1 == 2);
  }
  on_free(o);
  return 0;
}
int main(void)
{
  struct node *a = NULL;
  CERASTES_FOLD(nodes(a));
  struct node *b = NULL;
  CERASTES_FOLD(nodes(b));
  int r = p(&a, &b, 3);
  dispose_ref(&a);
  dispose_ref(&b);
  return r;
}
