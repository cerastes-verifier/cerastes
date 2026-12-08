#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void two(struct node *a, struct node *b, int k)
    CERASTES_REQUIRES((a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b)) && a != b && k >= 0)
    CERASTES_ENSURES((a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b)))
{
  CERASTES_INVARIANT(a == NULL || cerastes_owns_block(a))
  CERASTES_INVARIANT(b == NULL || cerastes_owns_block(b))
  CERASTES_INVARIANT(a != b && k >= 0)
  CERASTES_DECREASES(k)
  while (k > 0) {
    k = k - 1;
  }
}
