// expect: error postcondition @ L26
// mode: c++20; platform: linux
// verify-options: --stdlib=libstdc++
// twin: tests/vlibc/stdlib_freestanding_libstdcxx.cpp
// Pins: 0083 item 4 (d), question 2141: where libstdc++'s <stdlib.h> wrapper reads no platform header, vlibc's <stdlib.h> declares no labs, so ::labs is the program's own
// Pre-registered from record 0083 item 4 (d), before any run of this file: postcondition at the `return ::labs(1L)`
#include <version>
#undef _GLIBCXX_HOSTED
#undef _GLIBCXX_USE_C99_STDLIB
#include <stdlib.h>
#include <cerastes.h>

namespace fb
{
long labs(long)
    CERASTES_ENSURES(r, r == 2)
{
  return 2L;
}
} // namespace fb
using namespace fb;

long which()
    CERASTES_ENSURES(r, r == 1)
{
  return ::labs(1L);  // <- here
}
