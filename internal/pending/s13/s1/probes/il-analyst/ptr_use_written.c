#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
struct stack { CERASTES_OWNING struct node *head; };
void peek(struct stack *s, struct node *m)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(cerastes_owns_block(s))
{
}
void caller(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL)
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  struct node *n = s->head;
  struct node *m = n->next;
  if (m != NULL) { m->value = 1; }
  if (m != NULL) { CERASTES_FOLD(cerastes_owns_block(m)); }
  peek(s, m);
}
