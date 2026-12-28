// expect: rejected cerastes-unsupported_expression @ L9
// mode: c++20
// twin: tests/scalar/noexcept_literal_operand.cpp
// Pins: record 0011, amendment of 2026-12-28, (7): a named constant is no literal, though its value is `true`.
// Pre-registered from record 0011, amendment of 2026-12-28, (7) (question 2155), before edg-backend-B's rule stood.
#include <cerastes.h>

constexpr bool quiet = true;
int g(int) noexcept(quiet);  // <- here

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
