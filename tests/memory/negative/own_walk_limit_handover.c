// expect: error leak @ L28
// mode: c23, c++20
// twin: tests/memory/own_walk_write_each.c
// Pins: 0077 'Not built' (M8): a walk that hands a node over by a call whose contract holds a block site over it is no kept walk
// Pre-registered from record 0077 (S14), before any run on a build with kept walks; today's outcome, run on the frozen base (2026-12-24)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void node_touch(struct node *p)
    CERASTES_REQUIRES(cerastes_owns_block(p))
    CERASTES_ENSURES(cerastes_owns_block(p))
{
  (void)p;
}

void nodes_touch(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    node_touch(n);
    n = n->next;
  }  // <- here
}
