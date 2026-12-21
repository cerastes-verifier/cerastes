// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 6: the arguments of a call through a pointer are converted by the type's parameter types
// Pre-registered from record 0076 (draft of 2026-12-21), before any run
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

unsigned char low(unsigned char c)
{
  return c;
}

int pass(unsigned char (*f)(unsigned char), int x)
    CERASTES_REQUIRES(f != NULL && 0 <= x && x <= 255)
{
  return f(x);
}

int use(void)
{
  return pass(low, 200);
}
