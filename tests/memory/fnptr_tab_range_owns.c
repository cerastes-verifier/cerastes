// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: R5 R3: a table filled through `owns_range`; the contract compares elements with designators
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int unop_fn(int);

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

static int dec(int x)
{
  return x > INT_MIN ? x - 1 : x;
}

static void install(unop_fn **t, int n)
    CERASTES_REQUIRES(cerastes_owns_range(t, n) && n >= 2)
    CERASTES_ENSURES(cerastes_owns_range(t, n) && t[0] == inc && t[1] == dec)
{
  (void)n;
  t[0] = inc;
  t[1] = dec;
}

int main(void)
{
  unop_fn *t[3] = {0};
  install(t, 3);
  CERASTES_CHECK(t[0] == inc && t[1] == dec);
  return t[0](1) == 2 && t[1](1) == 0;
}
