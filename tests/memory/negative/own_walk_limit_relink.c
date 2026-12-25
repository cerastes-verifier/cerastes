// expect: error leak @ L22
// mode: c23, c++20
// twin: tests/memory/own_walk_write_each.c
// Pins: 0077 'Not built' (M8): a walk that stores into a link (relinks a node) is no kept walk
// Pre-registered from record 0077 (S14), before any run on a build with kept walks; today's outcome, run on the frozen base (2026-12-24)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void nodes_cut_each(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *next = n->next;
    n->next = next;
    n = next;
  }  // <- here
}
