// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0077 items 2, 6 and 9: a walk inside an ordinary loop that holds the list, run in every other round (a walk that did not run in this round gives nothing back, question 1417)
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
        n = n->next;
        i++;
      }
      (void)i;
    }
    k++;
  }
}
