// expect: rejected cerastes-config_macro_read @ L9
// mode: c++20; platform: linux
// twin: tests/annotations/config_own_macro_cpp.cpp
// verify-options: --stdlib=libstdc++
// Pins: record 0083 item 8 and record 0011 item 4, group C: libstdc++'s version macro `_GLIBCXX_RELEASE` names the library, and a build with another version reads another value: refused at the read. There is no must-verify form (the library's identity macros are refused in a verified file outside the build's check line, record 0083 item 8).
// Pre-registered from record 0083 item 9 and record 0011 item 4, for the counterpart programs that the il-analyst measured on the base driver (S/il-analyst/counterparts.md), before any run of this file.
#include <cerastes.h>
#include <cstdlib>
#if _GLIBCXX_RELEASE > 0  // <- here
#define HAS 1
#else
#define HAS 0
#endif

int f()
    CERASTES_ENSURES(r, r == 1)
{
  return HAS;
}
