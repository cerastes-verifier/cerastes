// expect: rejected cerastes-unsupported_expression @ L10
// mode: c++20
// twin: tests/vlibc/abs_call.c
// Pins: a limit of a call of `abs` in C++: with a constant argument the front end evaluates the call itself, as the builtin, and the folded call is refused (fail closed; decision 0012); an argument that is no constant is verified (abs_call.c), and so was this call in c23 in abs_call.c's first draft
// Written after abs_call.c's first draft, which held this call, was refused so in c++20 (2026-12-23)
#include <vlibc/stdlib.h>
#include <cerastes.h>
int lowest(void)
{
  return abs(-2147483647);
}
