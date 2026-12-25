// expect: rejected cerastes-unsupported_statement @ L20
// mode: c23, c++20
// twin: tests/memory/own_walk_write_each.c
// Pins: 0077 'Not built' (M8): a walk through a pointer to the link (`pp = &(*pp)->next`): the pointer to the link is no argument of the loop's instance, so today's refusal at the loop stands
// Pre-registered from record 0077 (S14), before any run on a build with kept walks; today's outcome, run on the frozen base (2026-12-24)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void nodes_to_end(struct node *n)
    CERASTES_REQUIRES(n != NULL && (n == NULL || cerastes_owns_block(n)))
    CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{
  struct node **pp = &n->next;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (*pp != NULL) {  // <- here
    pp = &(*pp)->next;
  }
}
