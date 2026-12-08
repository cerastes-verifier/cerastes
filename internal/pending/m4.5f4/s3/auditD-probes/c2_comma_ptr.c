#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

int first(struct node *n, int c)
    CERASTES_REQUIRES(cerastes_owns_block(n))
    CERASTES_ENSURES(r, cerastes_owns_block(n))
{
  int v = (c, n)->value;
  return v;
}
