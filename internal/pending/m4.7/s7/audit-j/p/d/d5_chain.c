#include "j.h"
int f(void)
{
  struct on *o = mk3();
  struct node *head = NULL;
  CERASTES_FOLD(nodes(head));
  push(&head, 1);
  if (o != NULL) {
    if (o->next != NULL) {
      o->next->value = 1;
      CERASTES_CHECK(nodes_count(head) == o->next->value);
    }
  }
  dispose_ref(&head);
  on_free(o);
  return 0;
}
int main(void)
{
  return f();
}
