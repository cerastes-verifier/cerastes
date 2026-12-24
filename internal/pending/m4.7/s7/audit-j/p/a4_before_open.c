#include "j.h"
int h(struct on *o, int key, int rounds)
    CERASTES_REQUIRES((o == NULL || cerastes_owns_block(o)) && 0 <= rounds)
    CERASTES_ENSURES(r, o == NULL || cerastes_owns_block(o))
{
  struct node *head = NULL;
  CERASTES_FOLD(nodes(head));
  push(&head, 7);
  if (o != NULL && o->next != NULL && o->next->next != NULL) {
    o->next->next->value = 4;
  }
  int i = 0;
  CERASTES_INVARIANT(o == NULL || cerastes_owns_block(o))
  CERASTES_INVARIANT(0 <= i && i <= rounds)
  CERASTES_DECREASES(rounds - i)
  while (i < rounds) {
    if (o != NULL && o->next != NULL) {
      struct on *m = o->next;
      switch (o->next->value) {
        case 1:
          break;
        default:
          m->value = key;
          break;
      }
      if (m->value == key) {
        return 1;
      }
    }
    i++;
  }
  dispose_ref(&head);
  return 0;
}
int main(void)
{
  struct on *c1 = on_new(1, NULL);
  struct on *c2 = on_new(2, c1);
  int r = h(c2, 1, 3);
  on_free(c2);
  return r == 0 ? 0 : 1;
}
