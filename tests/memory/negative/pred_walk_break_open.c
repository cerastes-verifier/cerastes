// expect: error permission @ L50
// expect: error postcondition @ L50
// mode: c23, c++20
// twin: tests/memory/pred_walk_break_open_fold_after.c
// Pins: 0077 item 7: a `break` with the node open and no `fold` behind the loop: nothing is given back, and the `return`'s rows find the list lent (they stand before the leak rows)
// Pre-registered from record 0077 (S14 session 2), before this test's first run; an outcome is a prediction; first-run correction (question 160): `permission` and `postcondition` at the `return`, not `leak` at the loop: the rows of the `return` stand before the leak rows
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

int nodes_find(struct node *head, int key)
    CERASTES_REQUIRES(nodes(head))
    CERASTES_ENSURES(r, nodes(head) && nodes_count(head) == cerastes_old_value(nodes_count(head)) && -1 <= r)
{
  struct node *n = head;
  int i = 0;
  int at = -1;
  CERASTES_INVARIANT(nodes(n) && 0 <= i && i <= INT_MAX - nodes_count(n) && -1 <= at && i + nodes_count(n) == cerastes_old_value(nodes_count(head)))
  CERASTES_DECREASES(nodes_count(n))
  CERASTES_KEEPS(nodes_count(n) <= INT_MAX - i, cerastes_whole(nodes_count(n)) == i + nodes_count(n))
  while (n != NULL) {
    CERASTES_UNFOLD(nodes(n));
    if (n->value == key) {
      at = i;
      break;
    }
    n = n->next;
    i++;
  }
  return at;  // <- here
}
