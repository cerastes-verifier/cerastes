// expect: rejected cerastes-unsupported_expression @ L8
// mode: c++20
// twin: tests/scalar/noexcept_literal_operand.cpp
// Pins: record 0011, amendment of 2026-12-28, (7): the operand is one literal under parentheses at most: `!false` is not.
// Pre-registered from record 0011, amendment of 2026-12-28, (7) (question 2155), before edg-backend-B's rule stood.
#include <cerastes.h>

int g(int) noexcept(!false);  // <- here

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
