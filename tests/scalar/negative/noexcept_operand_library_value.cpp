// expect: rejected cerastes-unsupported_expression @ L9
// mode: c++20
// twin: tests/scalar/noexcept_literal_operand.cpp
// Pins: record 0011, amendment of 2026-12-28, (7): the auditor's z3b: the operand is a value of the library's, the column of `std::source_location`, which the builds count otherwise.
// Pre-registered from record 0011, amendment of 2026-12-28, (7) (question 2155), before edg-backend-B's rule stood.
#include <source_location>
#include "../headers/noexcept_pick.h"

int foo(const char *) noexcept(std::source_location::current().column() > 40);  // <- here

int f(void)
    CERASTES_ENSURES(r, r == 2)
{
  decltype(&foo) q = nullptr;
  return pick(q);
}
