// expect: rejected cerastes-unsupported_annotation @ L39
// mode: c23, c++20
// twin: tests/memory/pred_walk_clause_guarded_when.c
// Pins: record 0088 item 1c names a loop's `keeps` clause (condition C's order, kept statement one array): an ordering of two members of the walked node is refused there as a part that the clause does not take (record 0077 item 11), and any other pointer variable by record 0070 item 11. The orderings that the clause accepts are those of the pair ptr_order_member_keeps(_wrong).c, held in internal/pending/m4.8/s1/keeps-held/ until the lint knows the form (S9). A session that lifts this refusal owes the pair for both conditions
// The form was probed before this file was written (no-Silicon runs on p1, M4.8 session 1, test-mutator-H-3): rejected
#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
  int other;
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

int nodes_length(struct node *head)
    CERASTES_REQUIRES(nodes(head))
    CERASTES_ENSURES(r, nodes(head))
{
  struct node *n = head;
  int i = 0;
  CERASTES_INVARIANT(nodes(n) && 0 <= i && i <= INT_MAX - nodes_count(n))
  CERASTES_DECREASES(nodes_count(n))
  CERASTES_KEEPS(n == NULL || &n->value < &n->other, cerastes_whole(nodes_count(n)) == i + nodes_count(n))  // <- here
  while (n != NULL) {
    CERASTES_UNFOLD(nodes(n));
    n = n->next;
    i++;
  }
  return i;
}
