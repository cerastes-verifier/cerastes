#include "j.h"
int g(struct node **n, int key, int rounds)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n) && nodes_count(*n) < 1000 && 0 <= rounds)
    CERASTES_ENSURES(r, cerastes_owns(*n) && nodes(*n) && nodes_count(*n) <= cerastes_old_value(nodes_count(*n)) + 2)
{
  struct on *o = mk3();
  push(n, 7);
  int i = 0;
  CERASTES_INVARIANT(o == NULL || cerastes_owns_block(o))
  CERASTES_INVARIANT(0 <= i && i <= rounds)
  CERASTES_DECREASES(rounds - i)
  while (i < rounds) {
    if (o != NULL) {
      struct on *m = o->next;
      if (m != NULL && m->next != NULL) {
        if (m->next->value == key) {
          CERASTES_CHECK(1 == 2);
          on_free(o);
          return 1;
        }
      }
    }
    i++;
    CERASTES_CHECK(1 == 2);
  }
  CERASTES_CHECK(1 == 2);
  push(n, 8);
  on_free(o);
  return 0;
}
int main(void)
{
  struct node *head = NULL;
  CERASTES_FOLD(nodes(head));
  int r = g(&head, 1, 3);
  dispose_ref(&head);
  return r == 1 ? 0 : 1;
}
