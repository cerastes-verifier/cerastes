// expect: rejected cerastes-unsupported_annotation @ L32
// expect: rejected cerastes-unsupported_annotation @ L39
// mode: c23, c++20
// twin: tests/memory/pred_place_push.c
// Pins: N2: a getter over `*n` where the list has no instance over the place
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

void in_requires(struct node **n)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes_count(*n) > 0)  // <- here
{
  (void)n;
}

int in_ensures(struct node **n)
    CERASTES_REQUIRES(cerastes_owns(*n))
    CERASTES_ENSURES(r, cerastes_owns(*n) && r == nodes_count(*n))  // <- here
{
  (void)n;
  return 0;
}
