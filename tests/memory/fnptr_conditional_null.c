// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 2, 4: `?:` with one arm a null constant, on each side
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int pick(int c, int (*f)(int), int x)
{
  int (*p)(int) = c != 0 ? inc : NULL;
  int (*q)(int) = c != 0 ? NULL : f;
  int a = x;
  if (p != NULL) {
    a = p(a);
  }
  if (q != NULL) {
    a = q(a);
  }
  return a;
}

int use(int x)
{
  return pick(x > 0, inc, x);
}
