// expect: error leak @ L37
// expect: error leak @ L44
// expect: error leak @ L51
// mode: c23, c++20
// twin: tests/memory/pred_place_two_instances.c
// Pins: record 0076 item 22: the retired pin's program: no `ensures`, so both lists are lost in each of the three functions
// Pre-registered from record 0076 item 22 and Part L's build reports, before any verifier run of it (the encoder alone had read it); an outcome is a prediction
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
    CERASTES_REQUIRES(cerastes_owns(*a) && cerastes_owns(*b) && nodes(*a) && nodes(*b))
{
  (void)a;
  (void)b;
}  // <- here

void place_and_parameter(struct node **n, struct node *m)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n) && nodes(m))
{
  (void)n;
  (void)m;
}  // <- here

void parameter_first(struct node **n, struct node *m)
    CERASTES_REQUIRES(nodes(m) && cerastes_owns(*n) && nodes(*n))
{
  (void)n;
  (void)m;
}  // <- here
