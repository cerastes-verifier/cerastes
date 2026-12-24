#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
struct stack { CERASTES_OWNING struct node *head; };
void in_loop(struct stack *s, int n)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL)
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  struct node *a = s->head;
  struct node *b = a->next;
  if (b == NULL) { abort(); }
  b->value = 1;
  CERASTES_DECREASES(n)
  while (n > 0) {
    if (n == 7) { return; }
    n = n - 1;
  }
}
