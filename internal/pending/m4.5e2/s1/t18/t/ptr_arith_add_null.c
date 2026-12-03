// expect: error null-dereference @ L11
// mode: c23, c++20
// twin: tests/memory/ptr_arith_null_param.c
// Pins: 0065 item 2: p + 1 on a pointer parameter that may be null: null-dereference ("adds to p, which may be null"), the first row of a non-named base. The contract allows null and gives an extent otherwise, CERASTES_REQUIRES(p == NULL || cerastes_owns_range(p, 2)), so that only the null row fails: with no contract the parameter also fails lifetime at the same line (row order lifetime then null, as for &p[i]), and with only cerastes_live(p) it is non-null and the bound row fails instead (out-of-bounds, no extent); corrected after audit round B's finding 1, question 160 and report 17
// Pre-registered from record 0065 item 2, before any run
#include <cerastes.h>
#include <stddef.h>
int *shift(int *p)
    CERASTES_REQUIRES(p == NULL || cerastes_owns_range(p, 2))
{
  return p + 1;  // <- here
}
