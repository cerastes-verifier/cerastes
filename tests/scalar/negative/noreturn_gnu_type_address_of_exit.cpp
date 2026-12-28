// expect: rejected cerastes-unsupported_expression @ L26
// mode: c++20
// twin: tests/scalar/noreturn_gnu_type_standard_address.cpp
// Pins: record 0011 (8): `decltype(&exit)` names a function of a system header that the header declares `__attribute__((__noreturn__))`; nothing in this file writes the attribute.  Native binary: `f()` returns 0 with g++-16 and 1 with clang++-21 (clang keeps the attribute in the function's type, so another overload is chosen); the claim is 0.
// Written from the text of record 0011, amendment of 2026-12-28, (8) (question 2042).
#include <cerastes.h>
#include <type_traits>
#include <cstdlib>

int pk(int)
    CERASTES_ENSURES(r, r == 0)
{
  return 0;
}
int pk(unsigned long)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
int pk(long)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}

typedef decltype(std::disjunction<std::is_same<decltype(&exit), void (*)(int) noexcept>, std::alignment_of<char>>::value + 0) T;

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  T t = 0;
  return pk(t);
}

int main()
{
  return f();
}
