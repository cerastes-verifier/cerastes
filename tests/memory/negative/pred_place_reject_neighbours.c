// expect: rejected cerastes-unsupported_annotation @ L33
// expect: rejected cerastes-unsupported_annotation @ L39
// expect: rejected cerastes-unsupported_annotation @ L45
// mode: c23, c++20
// twin: tests/memory/pred_place_keep.c
// Pins: N6: `n[0]`, `*(n + 0)` and `n[1]` are not the form `*n` (the IL says which is written)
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

void subscript(struct node **n)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(n[0]))  // <- here
{
  (void)n;
}

void plus_zero(struct node **n)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*(n + 0)))  // <- here
{
  (void)n;
}

void second(struct node **n)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(n[1]))  // <- here
{
  (void)n;
}
