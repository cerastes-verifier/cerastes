// expect: verified
// expect: native-ok
// mode: c++20; platform: linux
// verify-options: --stdlib=libstdc++
// Pins: 0083 item 4 (a): after <cstdlib> alone the global abs is the C library's int abs(int), with vlibc's contract, and abs(long) is std's alone
// Pre-registered from record 0083 "Tests" item 4 and the planning's probes b2 and b3, before any run of this file: verifies
#include <cstdlib>
#include <cerastes.h>

static_assert(__is_same(decltype(div(1L, 1L)), div_t), "the global div of two longs");

int magnitude(int v)
    CERASTES_REQUIRES(-100 <= v && v <= 100)
    CERASTES_ENSURES(r, 0 <= r && r <= 100)
{
  return abs(v);
}
