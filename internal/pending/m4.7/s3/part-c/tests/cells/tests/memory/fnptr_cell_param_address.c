// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 9: a parameter whose address is taken is copied into a cell at entry; the callee installs, and the call needs no test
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

static void install(int (**pp)(int))
    CERASTES_REQUIRES(cerastes_owns(*pp))
    CERASTES_ENSURES(cerastes_owns(*pp) && *pp == inc)
{
  *pp = inc;
}

static int apply(int (*f)(int), int x)
{
  install(&f);
  return f(x);
}

int use(int x)
{
  return apply(dec, x) > 0 && apply(NULL, x) > 0;
}
