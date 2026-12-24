#include "j.h"
int f(void)
{
  struct on *o = mk3();
  struct node *head = NULL;
  CERASTES_FOLD(nodes(head));
  push(&head, 1);
  if (o != NULL) {
    o->value = 1;
    CERASTES_CHECK(o->value == nodes_count(head));
  }
  dispose_ref(&head);
  on_free(o);
  return 0;
}
int main(void)
{
  return f();
}
