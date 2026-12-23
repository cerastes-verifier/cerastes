// expect: error function-type:precondition @ L20
// mode: c23, c++20
// twin: tests/memory/fnptr_ct_impl.c
// Pins: record 0076 items 1, 4, 5: a function that meets its contract type and needs more than the plain type of the same signature gives (the empty contract): reported only at the plain conversion
#include <cerastes.h>
#include <stddef.h>

typedef int nonneg_arg_fn(int x)
    CERASTES_REQUIRES(x >= 0);

int clip(int x)
    CERASTES_REQUIRES(x >= 0)
{
  return x < 100 ? x : 100;
}

int use(void)
{
  nonneg_arg_fn *a = clip;
  int (*b)(int) = clip;  // <- here
  a(1);
  return b != NULL;
}
