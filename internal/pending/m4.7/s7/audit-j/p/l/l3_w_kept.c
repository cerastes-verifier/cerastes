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
    free(o->next->next);
    int *g = get();
    *g = 5;
    CERASTES_CHECK(o->next->next->value == 3);
  }
  push(&head, 1);
  push(&head, 2);
  CERASTES_CHECK(nodes_count(head) == 2);
  dispose_ref(&head);
  on_free(o);
  return 0;
}
int main(void)
{
  return s2();
}
