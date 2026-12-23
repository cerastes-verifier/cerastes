// expect: rejected cerastes-unsupported_annotation @ L33
// expect: rejected cerastes-unsupported_annotation @ L40
// expect: rejected cerastes-unsupported_annotation @ L47
// mode: c23, c++20
// twin: tests/memory/pred_place_keep.c
// Pins: a second instance beside a place instance (the first commit; the commit that opens two instances flips this file)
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

void two_places(struct node **a, struct node **b)
    CERASTES_REQUIRES(cerastes_owns(*a) && cerastes_owns(*b) && nodes(*a) && nodes(*b))  // <- here
{
  (void)a;
  (void)b;
}

void place_and_parameter(struct node **n, struct node *m)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n) && nodes(m))  // <- here
{
  (void)n;
  (void)m;
}

void parameter_first(struct node **n, struct node *m)
    CERASTES_REQUIRES(nodes(m) && cerastes_owns(*n) && nodes(*n))  // <- here
{
  (void)n;
  (void)m;
}
