// expect: rejected cerastes-unsupported_annotation @ L49
// expect: rejected cerastes-unsupported_annotation @ L50
// mode: c23, c++20
// twin: tests/memory/pred_place_create_destroy.c
// Written from question 802 after the build (il-analyst-f); the lines are from its output, not pre-registered
// Pins: item 14: `owns(*n)` once
#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

struct holder {
  struct node *head;
  int tag;
};

CERASTES_PREDICATE bool nodes(struct node *n);

CERASTES_PURE int nodes_count(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(r, 0 <= r && r <= INT_MAX)
    CERASTES_DECREASES(nodes(n))
{
  return cerastes_unfolding(nodes(n), n == NULL ? 0 : 1 + nodes_count(n->next));
}

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next) && nodes_count(n->next) < INT_MAX);
}

void nodes_dispose(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_DECREASES(nodes_count(n))
{
  CERASTES_UNFOLD(nodes(n));
  if (n != NULL) {
    struct node *next = n->next;
    free(n);
    nodes_dispose(next);
  }
}

void f(struct node **n)
    CERASTES_REQUIRES(cerastes_owns(*n) && cerastes_owns(*n))  // <- here
    CERASTES_ENSURES(cerastes_owns(*n) && nodes(*n))  // <- here
{
}
