// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 9: a global of a contract type: the call gets the type's `ensures`
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int step_fn(int x)
    CERASTES_REQUIRES(0 <= x && x < 1000)
    CERASTES_ENSURES(r, r == x + 1);

static int step(int x)
    CERASTES_REQUIRES(0 <= x && x < 1000)
    CERASTES_ENSURES(r, r == x + 1)
{
  return x + 1;
}

static step_fn *g = step;

int main(void)
{
  CERASTES_CHECK(g == step);
  int r = g(1);
  CERASTES_CHECK(r == 2);
  return r;
}
