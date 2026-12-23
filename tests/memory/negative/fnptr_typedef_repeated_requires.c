// expect: error precondition @ L25
// mode: c23, c++20
// twin: tests/memory/fnptr_typedef_repeated.c
// Pins: record 0076 question 744, the contract type first: its `requires` is asked at a call through `FP`
#include <cerastes.h>
#include <stddef.h>

typedef int first_fn(int x)
    CERASTES_REQUIRES(x > 0)
    CERASTES_ENSURES(r, r > 0);
typedef first_fn *FP;
typedef int (*FP)(int x);

static int same(int x)
    CERASTES_REQUIRES(x > 0)
    CERASTES_ENSURES(r, r > 0)
{
  return x;
}

static int f(FP p)
    CERASTES_REQUIRES(p != NULL)
    CERASTES_ENSURES(r, r > 0)
{
  return p(-5);  // <- here
}

int use(void)
{
  int r = f(same);
  CERASTES_CHECK(r > 0);
  return r;
}
