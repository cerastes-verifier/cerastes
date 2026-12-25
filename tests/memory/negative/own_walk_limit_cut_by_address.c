// expect: error leak @ L31
// expect: error permission @ L32
// mode: c23, c++20
// twin: tests/memory/own_walk_saved_next.c
// Pins: 0077 items 1, 5 and 14 (question 1416): the body clears the passed node's link through its address and goes on along a saved pointer, so every node but the first would be leaked; item 1 refuses it as a kept walk (a call whose contract holds a permission atom over a node pointer), so today's `leak` stands
// Pre-registered from record 0077 (S14), before any run on a build with kept walks; today's outcome, run on the frozen base (2026-12-24)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void cut(struct node **pp)
    CERASTES_REQUIRES(cerastes_owns(*pp))
    CERASTES_ENSURES(cerastes_owns(*pp) && *pp == NULL)
{
  *pp = NULL;
}

void nodes_cut(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *x = n->next;
    cut(&n->next);
    n = x;
  }  // <- here
}  // <- here2
