// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 2, 4: a pointer compared with `f` and `&f`: the same function has one number, two functions have two, both are not null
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

int identity_of(void)
{
  int (*p)(int) = inc;
  CERASTES_CHECK(p == inc);
  CERASTES_CHECK(&inc == p);
  CERASTES_CHECK(p != dec);
  CERASTES_CHECK(p != NULL);
  return p(0);
}
