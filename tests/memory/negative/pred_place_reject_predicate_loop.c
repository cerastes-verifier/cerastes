// expect: rejected cerastes-unsupported_statement @ L37
// mode: c23, c++20
// twin: tests/memory/pred_place_keep.c
// Pins: N6: a predicate loop in a function that holds `owns(*n)` (record 0071 item 11: a permission atom)
// Pre-registered from record 0076 items 13 to 16 before Part N1's code; an outcome is a prediction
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

void walk(struct node **n)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n))
    CERASTES_ENSURES(cerastes_owns(*n) && *n == NULL)
{
  struct node *cur = *n;
  CERASTES_INVARIANT(nodes(cur))
  CERASTES_DECREASES(nodes_count(cur))
  while (cur != NULL) {  // <- here
    CERASTES_UNFOLD(nodes(cur));
    struct node *next = cur->next;
    free(cur);
    cur = next;
  }
  CERASTES_UNFOLD(nodes(cur));
  *n = NULL;
}
