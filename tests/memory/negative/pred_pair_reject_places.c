// expect: rejected cerastes-unsupported_annotation @ L30
// expect: rejected cerastes-unsupported_annotation @ L35
// expect: rejected cerastes-unsupported_annotation @ L40
// expect: rejected cerastes-unsupported_annotation @ L46
// expect: rejected cerastes-unsupported_annotation @ L51
// mode: c23, c++20
// twin: tests/memory/pred_place_two_instances.c
// Pins: record 0076 item 22, "Not built" (M8): beside a place, three instances, two predicates, one place twice, two lists that do not name the same places, and `owns(*a) && owns(*b)` with no instance
// Pre-registered from record 0076 item 22 and Part L's build reports, before any verifier run of it (the encoder alone had read it); an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next));
}

CERASTES_PREDICATE bool marks(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && marks(n->next));
}

void three_instances([[maybe_unused]] struct node **a, [[maybe_unused]] struct node **b, [[maybe_unused]] struct node *m)
    CERASTES_REQUIRES(cerastes_owns(*a) && nodes(*a) && cerastes_owns(*b) && nodes(*b) && nodes(m))  // <- here
{
}

void two_predicates([[maybe_unused]] struct node **a, [[maybe_unused]] struct node **b)
    CERASTES_REQUIRES(cerastes_owns(*a) && nodes(*a) && cerastes_owns(*b) && marks(*b))  // <- here
{
}

void one_place_twice([[maybe_unused]] struct node **a)
    CERASTES_REQUIRES(cerastes_owns(*a) && nodes(*a) && nodes(*a))  // <- here
{
}

void unequal_places([[maybe_unused]] struct node **a, [[maybe_unused]] struct node **b)
    CERASTES_REQUIRES(cerastes_owns(*a) && nodes(*a) && cerastes_owns(*b) && nodes(*b))
    CERASTES_ENSURES(cerastes_owns(*a) && nodes(*a))  // <- here
{
}

void two_lists_given_up([[maybe_unused]] struct node **a, [[maybe_unused]] struct node **b)
    CERASTES_REQUIRES(cerastes_owns(*a) && nodes(*a) && cerastes_owns(*b) && nodes(*b))  // <- here
    CERASTES_ENSURES(cerastes_owns(*a) && cerastes_owns(*b))
{
}
