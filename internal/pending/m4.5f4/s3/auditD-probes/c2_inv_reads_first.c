#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void nodes_dispose(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  CERASTES_INVARIANT(n == NULL || n->value == n->value)
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
  }
}
