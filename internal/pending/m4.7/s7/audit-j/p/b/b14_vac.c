#include "j.h"
int e(struct st *s)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(r, cerastes_owns_block(s))
{
  struct node *head = NULL;
  CERASTES_FOLD(nodes(head));
  int i = 0;
  if (s->head != NULL && s->head->next != NULL && 0 <= s->head->next->value && s->head->next->value <= 3) {
    CERASTES_INVARIANT(nodes(head) && 0 <= i && i <= 3 && nodes_count(head) <= i)
    CERASTES_DECREASES(3 - i)
    for (i = s->head->next->value; i < 3; ++i) {
      push(&head, i);
      CERASTES_CHECK(1 == 2);
    }
    CERASTES_CHECK(1 == 2);
  }
  dispose_ref(&head);
  return 0;
}
int main(void)
{
  return 0;
}
