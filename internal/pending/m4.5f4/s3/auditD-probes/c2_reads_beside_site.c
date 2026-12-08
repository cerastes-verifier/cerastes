#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

int f(struct stack *s, int *q)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_reads(*q))
    CERASTES_ENSURES(r, cerastes_owns_block(s) && cerastes_reads(*q))
{
  return *q;
}
