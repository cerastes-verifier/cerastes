// expect: error leak @ L56
// expect: error permission @ L56
// mode: c23, c++20
// twin: tests/memory/pred_walk_nested.c
// Pins: 0077 items 6 and 7: a `break` with the node open in a walk inside a loop: nothing is given back; the enclosing loop's back edge finds the rest of the list and the nodes passed
// Pre-registered from record 0077 (S14 session 2), before this test's first run; an outcome is a prediction; first-run correction (question 160): `leak` and `permission` at the outer loop's closing brace, not `leak` at the walk's: the enclosing loop's own rows stand first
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

void nodes_rounds(struct node *head, int rounds)
    CERASTES_REQUIRES(nodes(head) && 0 <= rounds)
    CERASTES_ENSURES(nodes(head) && nodes_count(head) == cerastes_old_value(nodes_count(head)))
{
  int k = 0;
  CERASTES_INVARIANT(nodes(head) && 0 <= k && k <= rounds && nodes_count(head) == cerastes_old_value(nodes_count(head)))
  CERASTES_DECREASES(rounds - k)
  while (k < rounds) {
    if (k % 2 == 0) {
      struct node *n = head;
      int i = 0;
      CERASTES_INVARIANT(nodes(n) && 0 <= i && i <= INT_MAX - nodes_count(n) && i + nodes_count(n) == cerastes_old_value(nodes_count(head)))
      CERASTES_DECREASES(nodes_count(n))
      CERASTES_KEEPS(nodes_count(n) <= INT_MAX - i, cerastes_whole(nodes_count(n)) == i + nodes_count(n))
      while (n != NULL) {
        CERASTES_UNFOLD(nodes(n));
        if (n->value == 0) {
          break;
        }
        n = n->next;
        i++;
      }
      (void)i;
    }
    k++;
  }  // <- here
}
