#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
struct stack { CERASTES_OWNING struct node *head; };
void drop(struct stack *s, struct stack *o)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(o))
    CERASTES_ENSURES(cerastes_owns_block(o))
{
  free(s);
}
