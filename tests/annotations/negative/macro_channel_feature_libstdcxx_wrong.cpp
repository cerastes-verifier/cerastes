// expect: error postcondition @ L15
// mode: c++20; platform: linux
// twin: tests/annotations/macro_channel_feature_libstdcxx.cpp
// verify-options: --stdlib=libstdc++
// Pins: the libstdc++ feature-macro positive with ONE seeded fault, a postcondition one too strong (`2 * x + 1`): the verifier really checked the body behind `<array>`.
// Pre-registered from record 0083 item 9 and record 0011 item 4, for the counterpart programs that the il-analyst measured on the base driver (S/il-analyst/counterparts.md), before any run of this file.
#define _GLIBCXX_ASSERTIONS 1
#include <array>
#include <cerastes.h>

int twice(int x)
    CERASTES_REQUIRES(0 <= x && x <= 100)
    CERASTES_ENSURES(r, r == 2 * x + 1)
{
  return x + x;  // <- here
}
