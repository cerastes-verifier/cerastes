// expect: rejected cerastes-program_macro_in_system_file @ L10
// mode: c++20; platform: linux
// twin: tests/annotations/macro_channel_libstdcxx_nested_ok.cpp
// verify-options: --stdlib=libstdc++
// Pins: 0011 item 4 (question 624): the program's `__builtin_expect` stands in the replacement list of libstdc++'s `__glibcxx_assert`, which `<vector>` expands inside the library's own code once `_GLIBCXX_ASSERTIONS` is on: the program's macro rewrites the library's assertion. The counterpart of macro_channel_libcxx_nested.cpp. g++ accepts it with a warning, so no native claim rests on it.
// Pre-registered from record 0083 item 9 and record 0011 item 4, for the counterpart programs that the il-analyst measured on the base driver (S/il-analyst/counterparts.md), before any run of this file.
#include <cerastes.h>
void evil();
#define _GLIBCXX_ASSERTIONS 1
#define __builtin_expect(c, v) (evil(), (c))  // <- here
#include <vector>

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  return 0;
}
