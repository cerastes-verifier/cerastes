// The atom owns(*n) by itself, a call that lends a member cell (&node->next), a store into *n and a free of the node
// *n holds: the emitted form of the cell's side.
#include <cerastes.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

void drop(struct node **n)
    CERASTES_REQUIRES(cerastes_owns(*n))
    CERASTES_ENSURES(cerastes_owns(*n))
{
}

void splice(struct node **n)
    CERASTES_REQUIRES(cerastes_owns(*n) && *n != NULL && cerastes_owns_block(*n))
    CERASTES_ENSURES(cerastes_owns(*n))
{
  struct node *node = *n;
  drop(&node->next);
  struct node *next = node->next;
  free(node);
  *n = next;
  drop(n);
}
