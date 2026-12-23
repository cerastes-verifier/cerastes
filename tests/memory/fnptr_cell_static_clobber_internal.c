// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8: the owner of the `static` local is not escaped (internal linkage, never converted), so a call through a pointer keeps the local's value
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

static void quiet(void)
{
}

static int run(void (*f)(void), int x)
    CERASTES_REQUIRES(f != NULL)
{
  static int (*s)(int);
  s = inc;
  f();
  return s(x);
}

int main(void)
{
  return run(quiet, 1) > 0;
}
