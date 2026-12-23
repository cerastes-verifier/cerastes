// expect: error check @ L15
// mode: c++20
// twin: tests/memory/static_local_ext_unnamed.cpp
// Pins: record 0076 item 8: an `extern "C"` owner is escaped
#include <cerastes.h>

void fire()
    CERASTES_ENSURES(true);

extern "C" int g(int x)
{
  static int n = 0;
  n = x;
  fire();
  CERASTES_CHECK(n == x);  // <- here
  return n;
}
