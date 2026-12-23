// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8: a `noreturn` declared-only function carries the `static` local in its `requires` only; nothing after the call sees it
#include <cerastes.h>

[[noreturn]] void die(void);

int g(int x)
{
  static int n = 0;
  n = x;
  if (x > 0)
  {
    die();
  }
  CERASTES_CHECK(n == x);
  return n;
}
