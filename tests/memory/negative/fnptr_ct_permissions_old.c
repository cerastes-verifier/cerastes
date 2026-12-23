// expect: error postcondition @ L18
// mode: c23, c++20
// twin: tests/memory/fnptr_ct_permissions.c
// Pins: record 0076 items 1, 6: `cerastes_old` in the type's `ensures` counts one up per call: two calls give 2, a claim of 3 fails
#include <cerastes.h>
#include <stddef.h>

typedef void step_op(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && *p >= 0 && *p < 1000)
    CERASTES_ENSURES(cerastes_owns(*p) && *p == cerastes_old(*p) + 1);

void twice(step_op *f, int *q)
    CERASTES_REQUIRES(f != NULL && cerastes_owns(*q) && *q == 0)
    CERASTES_ENSURES(cerastes_owns(*q) && *q == 3)
{
  f(q);
  f(q);
}  // <- here
