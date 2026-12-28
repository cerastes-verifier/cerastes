// expect: rejected cerastes-unsupported_expression @ L27
// mode: c++20
// twin: tests/scalar/noreturn_gnu_type_standard_address.cpp
// Pins: record 0011 (8): the mention is written by a macro; the report stands at the line that invokes it.  Native binary: `f()` returns 0 with g++-16 and 1 with clang++-21 (clang keeps the attribute in the function's type, so another overload is chosen); the claim is 0.
// Written from the text of record 0011, amendment of 2026-12-28, (8) (question 2042).
#include <cerastes.h>
#include <type_traits>
#include <cstdlib>
__attribute__((noreturn)) void ex(int);
#define ADDRESS_OF(f) &f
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

typedef decltype(std::disjunction<std::is_same<decltype(ADDRESS_OF(ex)), void (*)(int)>, std::alignment_of<char>>::value + 0) T;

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
