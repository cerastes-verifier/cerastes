// expect: error leak @ L25
// expect: error permission @ L26
// mode: c23, c++20
// twin: tests/memory/own_walk_saved_next.c
// Pins: 0077 item 1 (question 1416): the passed node's link cleared through an alias of the member (`pp = &n->next; *pp = NULL;`): no kept walk
// Pre-registered from record 0077 (S14), before any run on a build with kept walks; today's outcome, run on the frozen base (2026-12-24)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void nodes_cut_alias(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *x = n->next;
    struct node **pp = &n->next;
    *pp = NULL;
    n = x;
  }  // <- here
}  // <- here2
