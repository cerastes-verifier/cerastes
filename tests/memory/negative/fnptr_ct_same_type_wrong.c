// expect: error check @ L20
// mode: c23, c++20
// twin: tests/memory/fnptr_ct_same_type.c
// Pins: record 0076 items 1, 6: the value of `?:` between a contract type and its second typedef name has the type's contract and no more: `r == 1` is not promised
#include <cerastes.h>
#include <stddef.h>

typedef int first_fn(int x)
    CERASTES_REQUIRES(x >= 0)
    CERASTES_ENSURES(r, r >= 0);

typedef first_fn same_fn;

int probe(int c, first_fn *a, same_fn *b)
    CERASTES_REQUIRES(a != NULL && b != NULL)
{
  first_fn *q = c != 0 ? a : b;
  int r = q(1);
  CERASTES_CHECK(r >= 0);
  CERASTES_CHECK(r == 1);  // <- here
  return r;
}
