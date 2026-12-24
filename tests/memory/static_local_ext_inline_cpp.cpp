// expect: verified
// expect: native-ok
// mode: c++20
// Pins: a C++ `inline` function beside a `static` local is accepted: in C++ it has one definition, and a file that breaks that rule is trusted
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
  CERASTES_CHECK(s == 3);
  return s;
}
