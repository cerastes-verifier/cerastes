// expect: error permission @ L38
// mode: c23, c++20
// twin: tests/memory/pred_walk_push_all.c
// Pins: 0077 'Not built': a dereference of the walking pointer in the condition of a walk over a user's predicate (the cursor's node is inside its instance)
// Pre-registered from record 0077 (S14 session 2), before this test's first run; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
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

struct node *nodes_last_cond(struct node *head)
    CERASTES_REQUIRES(nodes(head) && head != NULL)
    CERASTES_ENSURES(r, nodes(head))
{
  struct node *n = head;
  CERASTES_INVARIANT(nodes(n) && n != NULL)
  CERASTES_DECREASES(nodes_count(n))
  CERASTES_KEEPS()
  while (n->next != NULL) {  // <- here
    CERASTES_UNFOLD(nodes(n));
    n = n->next;
  }
  return n;
}
