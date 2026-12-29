// expect: rejected cerastes-config_macro_read @ L12
// mode: c23, c++20
// twin: tests/scalar/config_differ_paste_listed_argument.c
// Pins: record 0011 (6): `_SIZE_T_DEFINED` behind <stdlib.h>: gcc's <stddef.h> defines it and clang's does not.  Native binary: `f()` returns 1 with gcc-16 and g++-16 and 2 with clang-21 and clang++-21; the claim is 2.
// Written from the text of record 0011, amendment of 2026-12-28, (6) (questions 2040 and 2154).
#include <cerastes.h>
#include <stdlib.h>

int f(void)
    CERASTES_ENSURES(r, r == 2)
{
#ifdef _SIZE_T_DEFINED
  return 1;
#else
  return 2;
#endif
}

int main(void)
{
  return f();
}
