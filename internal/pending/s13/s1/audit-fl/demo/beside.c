#include <cerastes.h>
#include <stdlib.h>
struct record { int id; int other; };
struct node { CERASTES_OWNING struct node *next; int value; };
struct stack { CERASTES_OWNING struct node *head; };
void both(struct stack *a, struct record *b)
    CERASTES_REQUIRES(cerastes_owns_block(a) && cerastes_owns_block(b))
    CERASTES_ENSURES(cerastes_owns_block(a) && cerastes_owns_block(b))
{
  b->id = b->other;
}
