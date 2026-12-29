// expect: rejected cerastes-unsupported_expression @ L28
// mode: c++20
// twin: tests/scalar/noreturn_gnu_type_standard_address.cpp
// Pins: record 0011 (8): Audit W3's e1.cpp, the type of `&ex` compared with a written pointer type: clang++-21 takes the other overload and reads outside `a`, so `main` returns 1; g++-16 returns 0; the claim `f() == 5` is false for clang.
// Written from the text of record 0011, amendment of 2026-12-28, (8) (question 2042).
#include <cerastes.h>
#include <type_traits>
#include <functional>
#include <utility>
__attribute__((noreturn)) void ex(int);
void ey(int);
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

typedef decltype(std::disjunction<std::is_same<decltype(&ex), void (*)(int)>, std::alignment_of<char>>::value + 0) T;

int f(void)
    CERASTES_ENSURES(r, r == 5)
{
  char a[1] = {5};
  T t = 0;
  return a[pk(t)];
}

int main()
{
  return f() == 5 ? 0 : 1;
}
