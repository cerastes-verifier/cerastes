// expect: rejected cerastes-config_macro_read @ L12
// mode: c23, c++20
// twin: tests/scalar/config_differ_ctype_no_call.c
// Pins: record 0011 (6), the names that the build's `-O` defines: `#ifdef htonl` behind <arpa/inet.h>.  Native binary: `f()` returns 1 at -O0 and 2 at -O2 (gcc-16, clang-21, g++-16, clang++-21); the claim is 1.
// Written from the text of record 0011, amendment of 2026-12-28, (6) (questions 2040 and 2154).
#include <cerastes.h>
#include <arpa/inet.h>

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
#ifdef htonl
  return 2;
#else
  return 1;
#endif
}

int main(void)
{
  return f();
}
