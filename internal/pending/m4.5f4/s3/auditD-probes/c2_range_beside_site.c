#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void f(struct stack *s, int *q)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_range(q, 2))
    CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns_range(q, 2))
{
  q[0] = 1;
}
