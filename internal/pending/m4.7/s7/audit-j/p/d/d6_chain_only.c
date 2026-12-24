#include "j.h"
int f(void)
{
  struct on *o = mk3();
  struct node *head = NULL;
  CERASTES_FOLD(nodes(head));
  push(&head, 1);
  if (o != NULL) {
    if (o->next != NULL) {
      CERASTES_CHECK(nodes_count(head) == 1 && o->next->value == o->next->value);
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
