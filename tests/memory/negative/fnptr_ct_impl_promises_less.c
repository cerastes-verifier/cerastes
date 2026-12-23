// expect: error function-type:postcondition @ L21
// mode: c23, c++20
// twin: tests/memory/fnptr_ct_impl.c
// Pins: record 0076 items 4, 5: an implementer that promises `r <= x` where the type says `r < x`: `function-type` at its conversion
#include <cerastes.h>
#include <stddef.h>

typedef int shrink_fn(int x)
    CERASTES_REQUIRES(x > 0)
    CERASTES_ENSURES(r, 0 <= r && r < x);

int halve(int x)
    CERASTES_REQUIRES(x > 0)
    CERASTES_ENSURES(r, 0 <= r && r <= x)
{
  return x / 2;
}

int use(void)
{
  shrink_fn *p = halve;  // <- here
  return p(8);
}
