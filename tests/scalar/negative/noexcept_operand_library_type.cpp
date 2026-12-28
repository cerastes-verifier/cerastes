// expect: rejected cerastes-unsupported_expression @ L19
// mode: c++20
// twin: tests/scalar/noexcept_literal_operand.cpp
// Pins: record 0011, amendment of 2026-12-28, (7): the auditor's nr3: the operand compares the type of a library function, `exit`, which the compilers give as their own.
// Pre-registered from record 0011, amendment of 2026-12-28, (7) (question 2155), before edg-backend-B's rule stood.
#include <stdlib.h>
#include <cerastes.h>

int pk(int (*)(int))
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
int pk(int (*)(int) noexcept)
    CERASTES_ENSURES(r, r == 2)
{
  return 2;
}
int foo(int) noexcept(__is_same(decltype(&exit), void (*)(int) noexcept));  // <- here

int f(void)
    CERASTES_ENSURES(r, r == 2)
{
  decltype(&foo) q = nullptr;
  return pk(q);
}
