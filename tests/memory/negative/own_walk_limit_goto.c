// expect: error leak @ L22
// mode: c23, c++20
// twin: tests/memory/own_walk_last.c
// Pins: 0077 'Not built' (M8): a function with a `goto` has no kept walk
// Pre-registered from record 0077 (S14), before any run on a build with kept walks; today's outcome, run on the frozen base (2026-12-24)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

int nodes_last(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  int last = 0;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    last = n->value;
    n = n->next;
  }  // <- here
  if (last < 0) {
    goto out;
  }
  last = 1;
out:
  return last;
}
