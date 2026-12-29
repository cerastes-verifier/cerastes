// expect: rejected cerastes-unsupported_expression @ L9
// mode: c++20
// twin: tests/scalar/noexcept_literal_operand.cpp
// Pins: record 0011, amendment of 2026-12-28, (7): the auditor's ub1: the operand asks whether a call can throw, of a function that the program declared without a header, and g++ and clang answer otherwise than the front end, so the overload over the function's type was another one and an array index was out of bounds in their builds.
// Pre-registered from record 0011, amendment of 2026-12-28, (7) (question 2155), before edg-backend-B's rule stood.
#include "../headers/noexcept_pick.h"

extern "C" int abs(int);
int foo(const char *) noexcept(noexcept(abs(1)));  // <- here

int f(void)
    CERASTES_ENSURES(r, r == 5)
{
  char a[1] = {5};
  decltype(&foo) q = nullptr;
  return a[pick(q) - 1];
}
