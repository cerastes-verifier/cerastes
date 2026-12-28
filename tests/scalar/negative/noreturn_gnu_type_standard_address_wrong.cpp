// expect: error postcondition @ L28
// mode: c++20
// twin: tests/scalar/noreturn_gnu_type_standard_address.cpp
// Pins: the twin of noreturn_gnu_type_standard_address: the claim is false, so the accepted program is really verified as written.
// Written from the text of record 0011, amendment of 2026-12-28, (8) (question 2042).
#include <type_traits>
#include <cerastes.h>

[[noreturn]] void die(int);

int pk(int)
    CERASTES_ENSURES(r, r == 0)
{
  return 0;
}
int pk(long)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}

static_assert(std::is_same_v<decltype(&die), void (*)(int)>);

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  int t = 0;
  return pk(t);  // <- fails
}

int main()
{
  return f();
}
