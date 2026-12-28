// expect: rejected cerastes-unsupported_expression @ L14
// mode: c23
// c-only: in C++ record 0011 (8) refuses the mention, with its own message
// twin: tests/scalar/noreturn_gnu_type_calls.cpp
// Pins: record 0011 (8) is for C++: in C the address of such a function is refused as before, by the older rule that reads no such function as a value (M8).
// Written from the text of record 0011, amendment of 2026-12-28, (8) (question 2042).
#include <cerastes.h>

__attribute__((noreturn)) void die(int);

int f(int x)
    CERASTES_ENSURES(r, r == x)
{
  void (*p)(int) = &die;
  (void)p;
  return x;
}
