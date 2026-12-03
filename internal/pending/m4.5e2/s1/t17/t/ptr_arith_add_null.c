// expect: error null-dereference @ L11
// mode: c23, c++20
// twin: tests/memory/ptr_arith_null_param.c
// Pins: 0065 item 2: p + 1 on a pointer parameter that may be null: null-dereference ("adds to p, which may be null"), the first row of a non-named base (the parameter's contract gives it liveness, CERASTES_REQUIRES(cerastes_live(p)), so that only the null row fails: the first version had no contract and a parameter with no contract also fails lifetime at the same line, row order lifetime then null, as for &p[i]; corrected after audit round B's finding 1 and question 160, the lifetime row dropped)
// Pre-registered from record 0065 item 2, before any run
#include <cerastes.h>

int *shift(int *p)
    CERASTES_REQUIRES(cerastes_live(p))
{
  return p + 1;  // <- here
}
