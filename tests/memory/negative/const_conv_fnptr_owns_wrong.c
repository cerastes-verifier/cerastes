// expect: error permission @ L26
// mode: c23, c++20
// twin: tests/memory/const_conv_fnptr_owns.c
// Pins: `owns` over a `K *const *` asks `write`: a `const` function-pointer local does not give it
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int (*unop)(int);

int f(unop const *pp)
    CERASTES_REQUIRES(cerastes_owns(*pp))
    CERASTES_ENSURES(r, cerastes_owns(*pp))
{
  return *pp != NULL;
}

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int use(void)
{
  unop const fp = inc;
  return f(&fp);  // <- here
}
