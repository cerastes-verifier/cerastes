// expect: error precondition @ L10
// mode: c23, c++20
// twin: tests/vlibc/abs_call.c
// Pins: the `requires` of `abs`: an argument that may be the most negative `int` (no absolute value of the type, undefined by C23 7.24.6.1p2) fails the call's precondition
// Pre-registered before any run of this file: precondition at the call
#include <vlibc/stdlib.h>
#include <cerastes.h>
int magnitude(int v)
{
  return abs(v);
}
