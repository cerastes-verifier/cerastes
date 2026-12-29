// expect: verified
// expect: native-ok
// mode: c++20
// Pins: record 0011 (8): the standard `[[noreturn]]` alone does not count, no compiler has it in the type: the address of such a function under `decltype` and as a template argument is accepted, and every build finds the type `void (*)(int)` (the `static_assert`).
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
    CERASTES_ENSURES(r, r == 0)
{
  int t = 0;
  return pk(t);  // <- fails
}

int main()
{
  return f();
}
