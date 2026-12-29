// expect: rejected cerastes-config_macro_read @ L11
// mode: c++20
// twin: tests/scalar/config_differ_concepts_condition.cpp
// Pins: record 0011 (6), group F: `__cpp_constexpr` is 201907 for the front end and 202002 for g++ and clang.  Native binary: `f()` returns 1 with g++-16 and clang++-21; the claim is 2.
// Written from the text of record 0011, amendment of 2026-12-28, (6) (questions 2040 and 2154).
#include <cerastes.h>

int f(void)
    CERASTES_ENSURES(r, r == 2)
{
#if __cpp_constexpr >= 202002L
  return 1;
#else
  return 2;
#endif
}

int main(void)
{
  return f();
}
