// expect: verified
// expect: native-ok
// mode: c++20; platform: linux
// verify-options: --stdlib=libstdc++
// Pins: 0011 item 4, "No program macro inside a trusted file" (question 624), the exemption in C++ for libstdc++: `_GLIBCXX_ASSERTIONS`, a switch of libstdc++ that its headers read only in `#if` directives, defined by the program before `<array>`. The counterpart of macro_channel_feature_libcxx.cpp. The twin is negative/macro_channel_feature_libstdcxx_wrong.cpp (a postcondition one too strong).
// Pre-registered from record 0083 item 9 and record 0011 item 4, for the counterpart programs that the il-analyst measured on the base driver (S/il-analyst/counterparts.md), before any run of this file.
#define _GLIBCXX_ASSERTIONS 1
#include <array>
#include <cerastes.h>

int twice(int x)
    CERASTES_REQUIRES(0 <= x && x <= 100)
    CERASTES_ENSURES(r, r == 2 * x)
{
  return x + x;
}
