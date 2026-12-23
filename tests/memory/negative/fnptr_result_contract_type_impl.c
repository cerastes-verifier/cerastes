// expect: error function-type:postcondition @ L35
// mode: c23, c++20
// twin: tests/memory/fnptr_result_contract_type.c
// Pins: R9: `return twice` is proved against the result's type
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int step_fn(int x)
    CERASTES_REQUIRES(0 <= x && x < 100)
    CERASTES_ENSURES(r, 0 <= r && r <= 100);

static int up(int x)
    CERASTES_REQUIRES(0 <= x && x < 100)
    CERASTES_ENSURES(r, r == x + 1)
{
  return x + 1;
}

static int twice(int x)
    CERASTES_REQUIRES(0 <= x && x < 100)
    CERASTES_ENSURES(r, r == 2 * x)
{
  return 2 * x;
}

static step_fn *pick(int k)
    CERASTES_ENSURES(r, r != NULL)
{
  if (k > 0)
  {
    return up;
  }
  return twice;  // <- here
}

int use(int k, int x)
    CERASTES_REQUIRES(0 <= x && x < 100)
{
  return pick(k)(x);
}
