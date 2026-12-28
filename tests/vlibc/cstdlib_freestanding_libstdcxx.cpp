// expect: verified
// expect: native-ok
// mode: c++20; platform: linux
// verify-options: --stdlib=libstdc++
// Pins: 0083 item 4 (a), question 2139: in libstdc++'s freestanding branch <cstdlib> reads no <stdlib.h>, so the forwarder adds nothing although the library's guard is defined; without its `defined(_STDLIB_H)` this verified RAND_MAX
// Pre-registered from record 0083 item 4 (a), before any run of this file: verifies
#include <version>
#undef _GLIBCXX_HOSTED
#undef _GLIBCXX_USE_C99_STDLIB
#include <cstdlib>
#include <cerastes.h>

int which()
    CERASTES_ENSURES(r, r == 2)
{
#ifdef RAND_MAX
  return 1;
#else
  return 2;
#endif
}
