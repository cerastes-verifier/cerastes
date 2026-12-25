// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0077 items 7 and 9 (question 1417) for a walk over a user's predicate: a round of the outer kept walk that has a null cursor does not run the inner walk, and the inner give-back, which stands behind the `if`, must not take the outer walk's wand (both walks have one shape, and both ends of that wand are null); `head` is required to be null because two walks of one shape are a false `leak` where the inner one runs (question 1423)
// Written after a first form with a list that may hold nodes, which ended in the limit of question 1423 (S14 session 2); an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

CERASTES_PREDICATE bool nodes(struct node *n);

CERASTES_PURE cerastes_seq(int) node_values(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_DECREASES(nodes(n))
{
  return cerastes_unfolding(nodes(n), n == NULL ? cerastes_seq_empty(int) : cerastes_seq_concat(cerastes_seq_of(int, n->value), node_values(n->next)));
}

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next));
}

void nodes_rounds(struct node *head)
    CERASTES_REQUIRES(nodes(head) && head == NULL)
    CERASTES_ENSURES(nodes(head))
{
  struct node *n = head;
  int k = 0;
  CERASTES_INVARIANT(nodes(n) && n == NULL && 0 <= k && k <= 10)
  CERASTES_DECREASES(10 - k)
  CERASTES_KEEPS()
  while (k < 10) {
    struct node *u = NULL;
    if (n != NULL) {
      CERASTES_UNFOLD(nodes(n));
      u = n->next;
      CERASTES_INVARIANT(nodes(u))
      CERASTES_DECREASES(cerastes_seq_len(node_values(u)))
      CERASTES_KEEPS()
      while (u != NULL) {
        CERASTES_UNFOLD(nodes(u));
        u = u->next;
      }
      n = n->next;
    }
    if (u != NULL) {
      k = 9;
    }
    k++;
  }
}
