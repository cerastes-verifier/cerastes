// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0083 item 10 (as built): a `push_macro` and `pop_macro` of a name of `<cerastes.h>` after the program's own include are the build's too.
// Pre-registered from record 0083 item 10 before the run.
#include <stdlib.h>
#include <cerastes.h>
#pragma push_macro("CERASTES_H")
#pragma pop_macro("CERASTES_H")

int arm(void)
    CERASTES_ENSURES(r, r == 1)
{
#ifdef CERASTES_H
  return 1;
#else
  return 2;
#endif
}
