// expect: verified
// expect: native-ok
// mode: c++20
// Pins: record 0076 item 8: an owner in an unnamed namespace has internal linkage and is not escaped
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

namespace {
int cb(int x, int (*f)(int))
    CERASTES_REQUIRES(f != NULL)
{
  static int n = 0;
  n = x;
  f(x);
  CERASTES_CHECK(n == x);
  return n;
}
}

int main()
{
  return cb(1, inc);
}
