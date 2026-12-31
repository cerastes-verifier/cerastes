// expect: rejected cerastes-config_macro_read @ L22
// mode: c++20
// twin: tests/scalar/config_differ_concepts_condition.cpp
// Pins: record 0011 (6): `__cpp_concepts` is refused in code alone: its value is one everywhere and its type is `long` for g++ and the front end and `int` for clang, so another overload is chosen.  Native binary: `f()` returns 2 with g++-16 and 1 with clang++-21; the claim is 2.
// Written from the text of record 0011, amendment of 2026-12-28, (6) (questions 2040 and 2154).
#include <cerastes.h>

int pk(int)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
int pk(long)
    CERASTES_ENSURES(r, r == 2)
{
  return 2;
}

int f(void)
    CERASTES_ENSURES(r, r == 2)
{
  return pk(__cpp_concepts);
}

int main(void)
{
  return f();
}
