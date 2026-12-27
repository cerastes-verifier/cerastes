// expect: error precondition @ L10
// mode: c23, c++20
// twin: tests/vlibc/abs_call.c
// Pins: the `requires` of `llabs`: an argument that may be the most negative `long long` fails the call's precondition (C23 7.24.6.1p2)
// Pre-registered from Audit T's probe (should-fix S1 of M5b's pin move), before any run of this file: precondition at the call
#include <vlibc/stdlib.h>
#include <cerastes.h>
long long magnitude(long long v)
{
  return llabs(v);
}
