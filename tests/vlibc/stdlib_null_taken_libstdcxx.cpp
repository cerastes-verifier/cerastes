// expect: verified
// expect: native-ok
// mode: c++20; platform: linux
// verify-options: --stdlib=libstdc++
// Pins: 0083 item 4 (c), question 2146 (Audit P, F3): the program's build has no NULL behind <stdlib.h> after the pop, so vlibc's header must not define it again
// Pre-registered from record 0083 item 4 (c), before any run of this file: verifies
#pragma push_macro("NULL")
#include <cmath>
#pragma pop_macro("NULL")
#include <stdlib.h>
#include <cerastes.h>

int which()
    CERASTES_ENSURES(r, r == 2)
{
#ifdef NULL
  return 1;
#else
  return 2;
#endif
}
