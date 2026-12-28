// expect: verified
// expect: native-ok
// mode: c++20
// verify-options: --stdlib=libc++
// Pins: 0011 item 4, "No program macro inside a trusted file" (question 624), the exemption in C++: `_LIBCPP_HARDENING_MODE`, libc++'s hardening switch, defined by the program before `<array>`; libc++'s <__config> reads it only in `#if` directives (and a comment), the continued `#if` at its line 175 included. The program verifies. The twin is negative/macro_channel_feature_libcxx_wrong.cpp (a postcondition one too strong). The native-ok compile of g++ (libstdc++) ignores the macro
// Pre-registered from record 0011 item 4's sub-item ("Exempt") and part-m-encoder.md section 5 item 17 (question 624), before any run on the fix: verifies (every use of the macro in the pinned libc++ is in a directive, grep of /usr/lib/llvm-21/include/c++/v1; the base build verifies the same text). Tied to libc++ (record 0083 item 9): the macro the program defines is libc++'s; under libstdc++ nothing reads it and the test would pin nothing.
#define _LIBCPP_HARDENING_MODE _LIBCPP_HARDENING_MODE_NONE
#include <array>
#include <cerastes.h>
int twice(int x)
    CERASTES_REQUIRES(0 <= x && x <= 100)
    CERASTES_ENSURES(r, r == 2 * x)
{
  return x + x;
}
