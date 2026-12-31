// expect: rejected cerastes-config_macro_read @ L23
// mode: c++20; platform: linux
// twin: tests/scalar/config_differ_paste_listed_argument.c
// Pins: record 0011 (6): `_MM_ROUND_MASK` is `0x6000` in gcc's <xmmintrin.h> and `(0x6000U)` in clang's, so another overload is chosen.  Native binary: `f()` returns 1 with g++-16 and 2 with clang++-21; the claim is 2. x86 only.
// Written from the text of record 0011, amendment of 2026-12-28, (6) (questions 2040 and 2154).
#include <cerastes.h>
#include <xmmintrin.h>

int pk(int)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
int pk(unsigned int)
    CERASTES_ENSURES(r, r == 2)
{
  return 2;
}

int f(void)
    CERASTES_ENSURES(r, r == 2)
{
  return pk(_MM_ROUND_MASK);
}

int main(void)
{
  return f();
}
