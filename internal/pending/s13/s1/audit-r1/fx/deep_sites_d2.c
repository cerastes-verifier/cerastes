#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
struct stack { CERASTES_OWNING struct node *head; };
void take(struct stack *s, struct stack *o)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(o))
    CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns_block(o))
{
}
void both(struct stack *s, struct stack *o)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(o) && s->head != NULL)
    CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns_block(o))
{
  struct node *a = s->head;
  struct node *b = a->next;
  if (b == NULL) { abort(); }
  b->value = 1;
  take(s, o);
}
