// expect: error termination @ L20
// expect: error leak @ L27
// expect: error permission @ L28
// mode: c23, c++20
// twin: tests/memory/own_walk_last.c
// Pins: 0077 'Not built' (M8): the cursor advanced by a loop inside the walk is no kept walk
// Pre-registered from record 0077 (S14), before any run on a build with kept walks; today's outcome, run on the frozen base (2026-12-24); first-run correction (question 160): the loop inside is a kept walk of its own (the outer invariant holds the cursor): item 6's row at its brace and, after its give-back, the outer invariant cannot be restored; the outer measure fails as before
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void nodes_skip_two(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    int k = 0;
    CERASTES_INVARIANT((n == NULL || cerastes_owns_block(n)) && 0 <= k && k <= 2)
    CERASTES_DECREASES(2 - k)
    while (n != NULL && k < 2) {
      n = n->next;
      k++;
    }  // <- here
  }
}
