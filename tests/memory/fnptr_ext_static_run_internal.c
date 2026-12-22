// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8: a function without a body that takes a pointer, called by an owner that is not escaped
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

void run(int (*cb)(int))
    CERASTES_ENSURES(true);

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

static int g(int x)
{
  static int n = 0;
  n = x;
  run(inc);
  CERASTES_CHECK(n == x);
  return n;
}

int main(void)
{
  return g(1);
}
