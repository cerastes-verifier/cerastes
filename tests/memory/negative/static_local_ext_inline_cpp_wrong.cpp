// expect: error check @ L19
// mode: c++20
// twin: tests/memory/static_local_ext_inline_cpp.cpp
// Pins: a wrong `check` beside what `static_local_ext_inline_cpp.cpp` pins
// Written for record 0076 item 8 (questions 835) before the code stood (test-mutator-c)
#include <cerastes.h>

inline void tick()
    CERASTES_ENSURES(1 == 1)
{
}

int count()
    CERASTES_ENSURES(r, r == 3)
{
  static int s;
  s = 3;
  tick();
  CERASTES_CHECK(s == 4);  // <- here
  return s;
}
