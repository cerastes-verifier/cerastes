// expect: error permission @ L43
// mode: c23, c++20
// Written for record 0076 items 13 to 16 after Part N1's code (test-mutator-e)
// The filter of predicate_place.c that frees the node and forgets `*n = next;`: the cell keeps the freed node, so the recursive call asks for an instance of it.
// tag::source[]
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
// Unlinks and frees every node with a negative value; `n` points to the first link.
void drop_negative(struct node **n)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n))
    CERASTES_ENSURES(cerastes_owns(*n) && nodes(*n) && nodes_count(*n) <= cerastes_old_value(nodes_count(*n)))
    CERASTES_DECREASES(nodes_count(*n))
{
  struct node *node = *n;
  if (node != NULL) {
    CERASTES_UNFOLD(nodes(node));
    if (node->value >= 0) {
      drop_negative(&node->next);
      CERASTES_FOLD(nodes(node));
    } else {
      free(node);
      drop_negative(n);  // the cell still holds `node`, which was freed
    }
  }
}
// end::source[]
