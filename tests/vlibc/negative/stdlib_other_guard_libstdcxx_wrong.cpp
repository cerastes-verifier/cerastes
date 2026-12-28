// expect: error postcondition @ L25
// mode: c++20; platform: linux
// verify-options: --stdlib=libstdc++
// twin: tests/vlibc/stdlib_other_guard_libstdcxx.cpp
// Pins: 0083 item 4 (d), Audit P N1: the macOS guard name defined on Linux passes the platform's header by for no build, so vlibc's <stdlib.h> must not take it for this platform's guard
// Pre-registered from record 0083 item 4 (d), before any run of this file: postcondition at the `return ::labs(1L)`
#define _GLIBCXX_STDLIB_H
#define _STDLIB_H_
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
