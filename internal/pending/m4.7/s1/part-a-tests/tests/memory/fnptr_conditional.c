// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 2, 4: `?:` whose arms are two designators, and a designator against a pointer value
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

int choose(int c, int x)
{
  int (*p)(int) = c != 0 ? inc : dec;
  CERASTES_CHECK(p == inc || p == dec);
  return p(x);
}

int fallback(int (*f)(int), int x)
{
  int (*p)(int) = f != NULL ? f : inc;
  return p(x);
}
