#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

struct node *g;

int first(struct node *n)
    CERASTES_REQUIRES(cerastes_owns_block(n))
    CERASTES_ENSURES(r, cerastes_owns_block(n))
{
  g = n;
  int v = g->value;
  return v;
}
