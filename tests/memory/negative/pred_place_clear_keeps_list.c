// expect: error leak @ L53
// mode: c23, c++20
// twin: tests/memory/pred_place_clear.c
// Pins: the leak exemption alone: the list is not empty, so the dropped instance is not over the value the `ensures` hands back and the bound holds
// From Audit N's probe mutation lane (no probe) (auditor-report-6.md), written after Part N1's code (test-mutator-e); not pre-registered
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

void clear(struct node **n)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n) && nodes_count(*n) > 0)
    CERASTES_ENSURES(cerastes_owns(*n) && nodes(*n))
{
  *n = NULL;
  CERASTES_FOLD(nodes(NULL));
}  // @end
