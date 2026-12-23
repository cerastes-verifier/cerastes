// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 9: a global through `owns` and `reads` in functions other than `main`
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

static int (*hook)(int);

static void install(void)
    CERASTES_REQUIRES(cerastes_owns(hook))
    CERASTES_ENSURES(cerastes_owns(hook) && hook == inc)
{
  hook = inc;
}

static int fire(int x)
    CERASTES_REQUIRES(cerastes_reads(hook) && hook != NULL)
    CERASTES_ENSURES(r, cerastes_reads(hook))
{
  return hook(x);
}

static void replace(void)
    CERASTES_REQUIRES(cerastes_owns(hook) && hook == inc)
    CERASTES_ENSURES(cerastes_owns(hook) && hook == dec)
{
  hook = dec;
}

int main(void)
{
  install();
  int a = fire(1);
  replace();
  CERASTES_CHECK(hook == dec);
  return (a > 0) + (fire(1) > 0) > 0;
}
