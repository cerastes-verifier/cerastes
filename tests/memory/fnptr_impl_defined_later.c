// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 items 4, 7: an implementer declared before its conversion and defined after it
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int late(int x);

int use(void)
{
  int (*p)(int) = late;
  return p(0);
}

int late(int x)
{
  return x < INT_MAX ? x + 1 : x;
}
