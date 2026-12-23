// expect: error permission @ L61
// mode: c23
// c-only: C folds `*&*n` to the node of `*n`; C++ keeps the three nodes (pred_place_reject_starred.cpp)
// twin: tests/memory/pred_place_starred.c
// Pins: item 13: the instance that `nodes(*&*n)` names is the cell value's: it was disposed
// Written from record 0076 items 13 to 16 after Part N1's code (test-mutator-e); the lines are the rule's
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

void keep_starred(struct node **n)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*&*n))
    CERASTES_ENSURES(cerastes_owns(*n) && nodes(*&*n))
{
  (void)n;
}

void disposed(struct node **n)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n))
    CERASTES_ENSURES(cerastes_owns(*n) && nodes(*n))
{
  struct node *old = *n;
  nodes_dispose(old);
  keep_starred(n);  // <- here
}
