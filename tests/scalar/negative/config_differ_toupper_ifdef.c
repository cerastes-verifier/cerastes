// expect: rejected cerastes-config_macro_read @ L14
// mode: c23
// c-only: glibc defines `toupper` as a macro in C alone
// twin: tests/scalar/config_differ_ctype_no_call.c
// Pins: record 0011 (6), the names that the build's `-O` defines: `#ifdef toupper` behind <ctype.h>.  Native binary: at -O0 `f()` returns 5 with gcc-16 and clang-21; at -O2 the macro is there and the program reads outside `a` (gcc-16 returned 1, clang-21 232); the claim is 5.
// Written from the text of record 0011, amendment of 2026-12-28, (6) (questions 2040 and 2154).
#include <cerastes.h>
#include <ctype.h>

int f(void)
    CERASTES_ENSURES(r, r == 5)
{
  char a[1] = {5};
#ifdef toupper
  return a[1];
#else
  return a[0];
#endif
}

int main(void)
{
  return f();
}
