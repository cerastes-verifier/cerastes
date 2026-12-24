#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
struct stack { CERASTES_OWNING struct node *head; };
void stack_swap(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  struct node *n = s->head;
  if (n == NULL) { return; }
  struct node *m = n->next;
  if (m == NULL) { return; }
  n->next = m->next;
  m->next = n;
  s->head = m;
}
