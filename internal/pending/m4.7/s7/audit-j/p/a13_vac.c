#include "j.h"
int d(struct st *s)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(r, cerastes_owns_block(s))
{
  struct node *head = NULL;
  CERASTES_FOLD(nodes(head));
  do {
    if (s->head == NULL || s->head->next == NULL) {
      break;
    }
    int x = s->head->next->value;
    push(&head, x);
    CERASTES_CHECK(1 == 2);
  } while (0);
  CERASTES_CHECK(1 == 2);
  dispose_ref(&head);
  return 0;
}
int main(void)
{
  return 0;
}
