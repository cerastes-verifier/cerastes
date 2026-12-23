// expect: rejected cerastes-unsupported_annotation @ L33
// mode: c23, c++20
// twin: tests/memory/pred_place_keep.c
// Pins: N6: an instance over `*n` in a loop invariant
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
{
  int i = 0;
  CERASTES_INVARIANT(nodes(*n) && 0 <= i && i <= 1)  // <- here
  CERASTES_DECREASES(1 - i)
  while (i < 1) {
    i = i + 1;
  }
}
