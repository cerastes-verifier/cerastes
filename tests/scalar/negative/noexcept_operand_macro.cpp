// expect: rejected cerastes-unsupported_expression @ L9
// mode: c++20
// twin: tests/scalar/noexcept_literal_operand.cpp
// Pins: record 0011, amendment of 2026-12-28, (7): a macro of the program's writes the specifier: reported where the specifier is, at the use.
// Pre-registered from record 0011, amendment of 2026-12-28, (7) (question 2155), before edg-backend-B's rule stood.
#include <cerastes.h>

#define QUIET noexcept(1 < 2)
int g(int) QUIET;  // <- here

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
