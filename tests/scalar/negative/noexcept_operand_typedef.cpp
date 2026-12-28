// expect: rejected cerastes-unsupported_expression @ L9
// mode: c++20
// twin: tests/scalar/noexcept_literal_operand.cpp
// Pins: record 0011, amendment of 2026-12-28, (7): the auditor's ub2: the specifier of a typedef's function type.
// Pre-registered from record 0011, amendment of 2026-12-28, (7) (question 2155), before edg-backend-B's rule stood.
#include "../headers/noexcept_pick.h"

extern "C" unsigned long strlen(const char *);
typedef int (*reader)(const char *) noexcept(noexcept(strlen("")));  // <- here

int f(void)
    CERASTES_ENSURES(r, r == 5)
{
  char a[1] = {5};
  reader q = nullptr;
  return a[pick(q) - 1];
}
