// expect: error invariant-preserved @ L38
// mode: c23, c++20
// twin: tests/memory/pred_walk_ghost_stays_put.c
// Pins: 0077 items 5 and 12: the loop goes on with a null cursor and changes a ghost: the `else` package fails for it
// Written from Audit F's program p/e6.c (S14 session 2), which ran on the frozen snapshot f1 before this file's first run (its `ensures` shortened here); an outcome is a prediction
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

int nodes_count_down(struct node *head, int k)
    CERASTES_REQUIRES(nodes(head) && 0 <= k)
    CERASTES_ENSURES(r, nodes(head) && r <= nodes_count(head))
{
  struct node *n = head;
  int i = 0;
  CERASTES_INVARIANT(nodes(n) && 0 <= i && i <= INT_MAX - nodes_count(n) && 0 <= k)
  CERASTES_DECREASES(k)
  CERASTES_KEEPS(nodes_count(n) <= INT_MAX - i, cerastes_whole(nodes_count(n)) == i + nodes_count(n))
  while (k > 0) {
    if (n != NULL) {
      CERASTES_UNFOLD(nodes(n));
      n = n->next;
      i++;
    } else {
      i = 0;
    }
    k--;
  }
  return i;
}
