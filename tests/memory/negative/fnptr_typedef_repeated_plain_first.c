// expect: error check @ L18
// mode: c23, c++20
// twin: tests/memory/fnptr_typedef_repeated.c
// Pins: record 0076 question 744, a stated limit: the plain declaration first: the second declaration's contract is not read, so a call through `FP` asks nothing and gives nothing
#include <cerastes.h>
#include <stddef.h>

typedef int first_fn(int x)
    CERASTES_REQUIRES(x > 0)
    CERASTES_ENSURES(r, r > 0);
typedef int (*FP)(int x);
typedef first_fn *FP;

int f(FP p)
    CERASTES_REQUIRES(p != NULL)
{
  int r = p(-5);
  CERASTES_CHECK(r > 0);  // <- here
  return r;
}
