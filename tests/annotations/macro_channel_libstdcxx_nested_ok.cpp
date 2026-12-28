// expect: verified
// expect: native-ok
// mode: c++20; platform: linux
// verify-options: --stdlib=libstdc++
// Pins: 0011 item 4 (question 624): the same program as negative/macro_channel_libstdcxx_nested.cpp without the program's `__builtin_expect`: `_GLIBCXX_ASSERTIONS` alone is a switch that libstdc++ reads in directives. The counterpart of macro_channel_libcxx_nested_ok.cpp.
// Pre-registered from record 0083 item 9 and record 0011 item 4, for the counterpart programs that the il-analyst measured on the base driver (S/il-analyst/counterparts.md), before any run of this file.
#include <cerastes.h>
void evil();
#define _GLIBCXX_ASSERTIONS 1
#include <vector>

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  return 0;
}
