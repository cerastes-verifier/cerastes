// expect: error check @ L19
// mode: c23, c++20
// twin: tests/memory/static_local_ext_inline_static.c
// Pins: a wrong `check` beside what `static_local_ext_inline_static.c` pins
// Written for record 0076 item 8 (questions 835) before the code stood (test-mutator-c)
#include <cerastes.h>

static inline void tick(void)
    CERASTES_ENSURES(1 == 1)
{
}

int count(void)
    CERASTES_ENSURES(r, r == 3 || r == 0)
{
  static int s;
  s = 3;
  tick();
  CERASTES_CHECK(s == 4);  // <- here
  int v = s;
  s = 0;
  return v;
}
