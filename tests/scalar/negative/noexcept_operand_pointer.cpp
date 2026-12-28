// expect: rejected cerastes-unsupported_expression @ L13
// mode: c++20
// twin: tests/scalar/noexcept_literal_operand.cpp
// Pins: record 0011, amendment of 2026-12-28, (7): the specifier of a pointer variable's function type.
// Pre-registered from record 0011, amendment of 2026-12-28, (7) (question 2155), before edg-backend-B's rule stood.
#include <cerastes.h>



int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  int (*p)(int) noexcept(1 < 2) = nullptr;  // <- here
  return p == nullptr ? 1 : 0;
}
