// expect: error check @ L20
// mode: c23, c++20
// twin: tests/memory/static_local_ext_struct.c
// Pins: record 0076 item 8: a `static` structure of an exported function is unknown after a declared-only function
#include <cerastes.h>

struct P
{
  int v;
};

void fire(void)
    CERASTES_ENSURES(true);

int owner(int x)
{
  static struct P s;
  s.v = x;
  fire();
  CERASTES_CHECK(s.v == x);  // <- here
  return s.v;
}
