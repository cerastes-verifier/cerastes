// expect: error precondition @ L19
// mode: c23, c++20
// twin: tests/memory/fnptr_ct_typedef_twice.c
// Pins: record 0076 items 1, 12: after the second, equal typedef the contract is still there: a call that breaks its `requires` by one
#include <cerastes.h>
#include <stddef.h>

typedef int twice_fn(int x)
    CERASTES_REQUIRES(x >= 0)
    CERASTES_ENSURES(r, r >= x);

typedef int twice_fn(int y)
    CERASTES_REQUIRES(y >= 0)
    CERASTES_ENSURES(s, s >= y);

int apply(twice_fn *p)
    CERASTES_REQUIRES(p != NULL)
{
  return p(-1);  // <- here
}
