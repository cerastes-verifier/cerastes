// expect: rejected cerastes-unsupported_annotation @ L30
// mode: c23, c++20
// twin: tests/memory/pred_walk_clause_param.c
// Pins: 0077 item 11: a shift of a getter's value by a constant count outside the width is refused at the clause
// Written from the re-read RF's program ob/bad_shr32.c (S14 session 2, second part, finding 7), which ran on the frozen snapshot f3 before this file's first run; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>
struct node { struct node *next; int value; };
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
int f(struct node *h)
    CERASTES_REQUIRES(nodes(h))
    CERASTES_ENSURES(r, nodes(h) && r == nodes_count(h))
{
  struct node *n = h;
  int i = 0;
  CERASTES_INVARIANT(nodes(n) && 0 <= i && i <= INT_MAX - nodes_count(n))
  CERASTES_DECREASES(nodes_count(n))
  CERASTES_KEEPS(nodes_count(n) <= INT_MAX - i, cerastes_whole(nodes_count(n)) == i + nodes_count(n) && (i == 0 || (nodes_count(n) >> 32 >= 0)))
  while (n != NULL) {
    CERASTES_UNFOLD(nodes(n));
    n = n->next;
    i++;
  }
  return i;
}
