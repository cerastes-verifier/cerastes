// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 6: a pointer local without an initializer, assigned on both branches and then called
// Pre-registered from record 0076 (draft of 2026-12-21), before any run
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int dec(int x)
{
  return x > INT_MIN ? x - 1 : x;
}

int pick(int c, int x)
{
  int (*p)(int);
  if (c != 0) {
    p = inc;
  } else {
    p = dec;
  }
  return p(x);
}
