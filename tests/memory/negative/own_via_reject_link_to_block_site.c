// expect: rejected cerastes-unsupported_expression @ L25
// mode: c23, c++20
// twin: tests/memory/own_via_read.c
// Pins: 0073 'Not built': a link passed to a function that takes the node by its block site as a non-null pointer (`node_free(t->left)`)
// Pre-registered from record 0073, Not built (S13), before any run; one rejection
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void node_free(struct node *n)
    CERASTES_REQUIRES(cerastes_owns_block(n) && n->next == NULL)
{
  free(n);
}

void drop_second(struct node *n)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{
  if (n->next != NULL && n->next->next == NULL) {
    node_free(n->next);  // <- here
    n->next = NULL;
  }
}
