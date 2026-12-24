#include "j.h"
int *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
int s2(void)
{
  static int cnt;
  cnt = 3;
  struct on *o = mk3();
  struct node *head = NULL;
  CERASTES_FOLD(nodes(head));
  if (o != NULL && o->next != NULL && o->next->next != NULL) {
    o->next->next->value = cnt;
    int *g = get();
    *g = 5;
    CERASTES_CHECK(o->next->next->value == 3);
    CERASTES_CHECK(1 == 2);
  }
  int i = 0;
  CERASTES_INVARIANT(nodes(head) && 0 <= i && i <= 2 && nodes_count(head) == i)
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    push(&head, i);
    ++i;
  }
  CERASTES_CHECK(1 == 2);
  dispose_ref(&head);
  on_free(o);
  return 0;
}
int main(void)
{
  return s2();
}
