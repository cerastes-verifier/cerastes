// expect: rejected cerastes-unsupported_statement @ L20
// mode: c23, c++20
// twin: tests/memory/own_walk_last.c
// Pins: 0077 'Not built' (M8), item 10 lifts the refusal for kept walks only: the cursor assigned in the loop's condition is no kept walk, so the dereference in the condition is still refused
// Pre-registered from record 0077 (S14), before any run on a build with kept walks; today's outcome, run on the frozen base (2026-12-24)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

int nodes_count_after_first(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{
  int k = 0;
  CERASTES_INVARIANT((n == NULL || cerastes_owns_block(n)) && 0 <= k && k <= 1)
  while (n != NULL && (n = n->next) != NULL) {  // <- here
    k = 1;
  }
  return k;
}
