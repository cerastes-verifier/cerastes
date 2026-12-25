// expect: error invariant-entry @ L38
// mode: c23, c++20
// twin: tests/memory/pred_walk_clause_guarded_or.c
// Pins: 0077 items 11 and 12: the same walk where the first guard is negated, so it excludes nothing where the loop begins: `nodes_count(n) + 1` can overflow at entry
// Written from the re-read RF's program s/t_oo_bad.c (S14 session 2, finding 3), which ran on the frozen snapshot f2 before this file's first run; an outcome is a prediction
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
    CERASTES_ENSURES(r, nodes(head) && r == nodes_count(head))
{
  struct node *n = head;
  int i = 0; (void)k;
  CERASTES_INVARIANT(nodes(n) && 0 <= i && i <= INT_MAX - nodes_count(n))
  CERASTES_DECREASES(nodes_count(n))
  CERASTES_KEEPS(nodes_count(n) <= INT_MAX - i, cerastes_whole(nodes_count(n)) == i + nodes_count(n) && (i != 0 || (k == 3 || nodes_count(n) + 1 > 0)))
  while (n != NULL) {
    CERASTES_UNFOLD(nodes(n));
    n = n->next;
    i++;
  }
  return i;
}
