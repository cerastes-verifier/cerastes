// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a `static inline` function beside a `static` local: its body is the one that runs, so the local keeps its value across the call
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
  CERASTES_CHECK(s == 3);
  int v = s;
  s = 0;
  return v;
}
