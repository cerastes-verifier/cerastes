#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void f(struct node *n, struct node *m)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && cerastes_live(m))
    CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{
  (void)m;
}
