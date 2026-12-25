// expect: error fold @ L47
// expect: error invariant-preserved @ L39
// mode: c23, c++20
// twin: tests/memory/pred_walk_clause_guarded_when.c
// Pins: 0077 items 7, 11 and 12: the same walk where the first guard is negated: `nodes_count(n) + 1` can overflow in `when`, over the node an iteration passed (the clause) and over the cursor (the give-back, at the loop's closing brace)
// Written from the re-read RF's program s/w_oo_bad.c (S14 session 2, finding 3), which ran on the frozen snapshot f2 before this file's first run; the `fold` line was set after that run (record item 7: the rows of a give-back stand at the closing brace of the loop)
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

int nodes_length(struct node *head, int k)
    CERASTES_REQUIRES(nodes(head) && 0 <= k)
    CERASTES_ENSURES(r, nodes(head))
{
  struct node *n = head;
  int i = 0;
  CERASTES_INVARIANT(nodes(n) && 0 <= i && i <= INT_MAX - nodes_count(n))
  CERASTES_DECREASES(nodes_count(n))
  CERASTES_KEEPS((i != 0 || (k == 3 || nodes_count(n) + 1 > 0)) && nodes_count(n) <= INT_MAX - i, cerastes_whole(nodes_count(n)) == i + nodes_count(n))
  while (n != NULL) {
    if (i == k) {
      break;
    }
    CERASTES_UNFOLD(nodes(n));
    n = n->next;
    i++;
  }
  return i;
}
