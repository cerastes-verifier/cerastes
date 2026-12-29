// expect: error postcondition @ L14
// mode: c++20
// twin: tests/annotations/macro_channel_feature_libcxx.cpp
// verify-options: --stdlib=libc++
// Pins: 0011 item 4 (question 624): the libc++ feature-macro positive with ONE seeded fault, a postcondition one too strong (`2 * x + 1`): the verifier really checked the body
// Pre-registered from record 0011 item 4's sub-item and part-m-encoder.md section 5 item 17 (question 624), before any run on the fix: `error postcondition` at the return. Tied to libc++ (record 0083 item 9): the macro the program defines is libc++'s; under libstdc++ nothing reads it and the test would pin nothing.
#define _LIBCPP_HARDENING_MODE _LIBCPP_HARDENING_MODE_NONE
#include <array>
#include <cerastes.h>
int twice(int x)
    CERASTES_REQUIRES(0 <= x && x <= 100)
    CERASTES_ENSURES(r, r == 2 * x + 1)
{
  return x + x;  // <- here
}
