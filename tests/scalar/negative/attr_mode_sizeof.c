// expect: rejected cerastes-unsupported_attribute @ L11
// mode: c23, c++20
// twin: tests/scalar/attr_allowed_ok.c
// Pins: 0011, the amendment: `sizeof(int __attribute__((mode(__QI__))))` is 1 for the front end and gcc and 4 for clang: the front end applies it to the type and records no attribute entry. Accepted, `r == 1` verifies of a program clang builds to return 4
// Pre-registered from record 0011 (the amendment of 2026-12-26) before the code
#include <cerastes.h>

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return (int)sizeof(int __attribute__((mode(__QI__))));
}
