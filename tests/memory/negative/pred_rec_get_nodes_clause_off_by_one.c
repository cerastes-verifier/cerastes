// expect: error overflow @ L22
// mode: c23, c++20
// twin: tests/memory/pred_rec_get_nodes.c
// Pins: 0070 items 1 and 8 (overflow at the boundary): the value clause says `<= INT_MAX` where `< INT_MAX` is needed: a tail of count INT_MAX makes `1 + nodes_count(n->next)` overflow in the getter's definition check (the getter's `ensures` has no upper bound: it would fail too); no `main`
// Pre-registered from record 0070 items 1, 8 and 14, before any run (a gap found by the mutation run of Part B, report 12); one error: `overflow` at the getter's `return` (the `+`)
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
    CERASTES_ENSURES(r, 0 <= r)
    CERASTES_DECREASES(nodes(n))
{
  return cerastes_unfolding(nodes(n), n == NULL ? 0 : 1 + nodes_count(n->next));  // <- here
}

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next) && nodes_count(n->next) <= INT_MAX);
}
