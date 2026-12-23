// expect: rejected cerastes-unsupported_annotation @ L17
// expect: rejected cerastes-unsupported_annotation @ L25
// mode: c23, c++20
// twin: tests/memory/pred_place_keep.c
// Pins: N6: the list predicate of `owning` fields over a place, in a `requires` and in an `ensures`
// Pre-registered from record 0076 items 13 to 16 before Part N1's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void over_requires(struct node **n)
    CERASTES_REQUIRES(cerastes_owns(*n) && cerastes_owns_block(*n))  // <- here
    CERASTES_ENSURES(cerastes_owns(*n))
{
  (void)n;
}

void over_ensures(struct node **n)
    CERASTES_REQUIRES(cerastes_owns(*n))
    CERASTES_ENSURES(cerastes_owns(*n) && cerastes_owns_block(*n))  // <- here
{
  (void)n;
}
