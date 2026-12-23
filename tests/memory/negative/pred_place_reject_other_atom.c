// expect: rejected cerastes-unsupported_annotation @ L32
// expect: rejected cerastes-unsupported_annotation @ L38
// mode: c23, c++20
// twin: tests/memory/pred_place_keep.c
// Pins: N3: the only atom beside an instance is that `owns(*n)`: a block atom of the list's head, and the `owns` of another cell, are refused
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

void block_atom(struct node **n)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n) && cerastes_owns_block(*n))  // <- here
{
  (void)n;
}

void other_cell(struct node **n, struct node **m)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n) && cerastes_owns(*m))  // <- here
{
  (void)n;
  (void)m;
}
