// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 9: a static initializer `= f` and `= &f` is a conversion site and a known value leaf: `main` knows them and calls them; a copy of one into another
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

static int (*gi)(int) = inc;
static int (*gd)(int) = &dec;
static int (*gz)(int) = NULL;

int main(void)
{
  CERASTES_CHECK(gi == inc && gd == dec && gz == NULL);
  CERASTES_CHECK(gi != gd);
  gz = gd;
  return (gi(1) > 0) + (gd(1) > 0) + (gz(1) > 0) > 3;
}
