// expect: error function-type:postcondition @ L23
// mode: c23, c++20
// twin: tests/memory/fnptr_ct_impl.c
// Pins: record 0076 items 3, 5: one function converted to two contract types of one signature: proved for each, reported only at the conversion to the one it does not meet
#include <cerastes.h>
#include <stddef.h>

typedef int nonneg_fn(void)
    CERASTES_ENSURES(r, r >= 0);

typedef int positive_fn(void)
    CERASTES_ENSURES(r, r > 0);

int zero(void)
    CERASTES_ENSURES(r, r == 0)
{
  return 0;
}

int use(void)
{
  nonneg_fn *a = zero;
  positive_fn *b = zero;  // <- here
  return a() > 0 && b != NULL;
}
