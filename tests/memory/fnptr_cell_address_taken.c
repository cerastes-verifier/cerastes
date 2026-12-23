// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 9 (a local whose address is taken is a cell): read and written through its address and by name; a call through a pointer keeps its value
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

static int dec(int x)
{
  return x > INT_MIN ? x - 1 : x;
}

static void quiet(void)
{
}

int use(int x)
{
  int (*p)(int) = inc;
  int (**pp)(int) = &p;
  *pp = dec;
  CERASTES_CHECK(p == dec);
  void (*n)(void) = quiet;
  n();
  int r = p(x) > 0;
  p = inc;
  return (*pp)(x) > r;
}
