// expect: rejected cerastes-config_macro_read @ L12
// mode: c23, c++20; platform: linux
// twin: tests/scalar/config_differ_paste_listed_argument.c
// Pins: record 0011 (6): `bit_PKU` of <cpuid.h> has another value in gcc's header than in clang's.  Native binary: `f()` returns 8 with gcc-16 and g++-16 and 4 with clang-21 and clang++-21; the claim is 4. x86 only.
// Written from the text of record 0011, amendment of 2026-12-28, (6) (questions 2040 and 2154).
#include <cerastes.h>
#include <cpuid.h>

int f(void)
    CERASTES_ENSURES(r, r == 4)
{
  return bit_PKU;
}

int main(void)
{
  return f();
}
