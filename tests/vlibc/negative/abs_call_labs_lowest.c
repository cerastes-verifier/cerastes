// expect: error precondition @ L10
// mode: c23, c++20
// twin: tests/vlibc/abs_call.c
// Pins: the `requires` of `labs`: an argument that may be the most negative `long` fails the call's precondition (C23 7.24.6.1p2)
// Pre-registered from Audit T's probe (should-fix S1 of M5b's pin move), before any run of this file: precondition at the call
#include <vlibc/stdlib.h>
#include <cerastes.h>
long magnitude(long v)
{
  return labs(v);
}
