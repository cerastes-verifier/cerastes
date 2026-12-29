// expect: rejected cerastes-program_macro_in_system_file @ L9
// mode: c++20; platform: linux
// twin: tests/annotations/macro_channel_feature_libstdcxx.cpp
// verify-options: --stdlib=libstdc++
// Pins: 0011 item 4 (question 624): `_GLIBCXX_THROW_OR_ABORT`, expanded directly in <optional>'s own code, defined by the program as a call of its own function: the program's macro rewrites what libstdc++ does where it cannot throw.
// Pre-registered from record 0083 item 9 and record 0011 item 4, for the counterpart programs that the il-analyst measured on the base driver (S/il-analyst/counterparts.md), before any run of this file.
#include <cerastes.h>
void evil();
#define _GLIBCXX_THROW_OR_ABORT(_EXC) evil()  // <- here
#include <optional>

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  return 0;
}
