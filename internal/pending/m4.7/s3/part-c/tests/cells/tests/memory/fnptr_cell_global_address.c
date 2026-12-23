// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 9: the address of a global as a `K **` value: passed, kept in a local, called through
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

static int (*hook)(int) = dec;

static void install(int (**pp)(int))
    CERASTES_REQUIRES(cerastes_owns(*pp))
    CERASTES_ENSURES(cerastes_owns(*pp) && *pp == inc)
{
  *pp = inc;
}

int main(void)
{
  install(&hook);
  CERASTES_CHECK(hook == inc);
  int (**pp)(int) = &hook;
  return (*pp)(1) > 0;
}
