// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0077 item 5: a ghost of the clause (`j - 2000`) changes in an iteration that does not move the cursor: the wand of the invariant is made again from the old one (the step's `else` package)
// Written from Audit F's program p/e3.c (S14 session 2), which ran on the frozen snapshot f1 before this file's first run; an outcome is a prediction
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

int nodes_step_even(struct node *head, int k)
    CERASTES_REQUIRES(nodes(head) && 0 <= k)
    CERASTES_ENSURES(r, nodes(head) && r <= nodes_count(head))
{
  struct node *n = head;
  int i = 0;
  int j = 0;
  CERASTES_INVARIANT(nodes(n) && 0 <= i && i <= INT_MAX - nodes_count(n) && 0 <= k && 0 <= j && j <= 1000)
  CERASTES_DECREASES(k, nodes_count(n))
  CERASTES_KEEPS(nodes_count(n) <= INT_MAX - i && nodes_count(n) > j - 2000, cerastes_whole(nodes_count(n)) == i + nodes_count(n))
  while (n != NULL && k > 0) {
    if (k % 2 == 0) {
      CERASTES_UNFOLD(nodes(n));
      n = n->next;
      i++;
    } else if (j < 1000) {
      j++;
    }
    k--;
  }
  (void)j;
  return i;
}
