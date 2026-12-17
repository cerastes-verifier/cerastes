// expect: rejected cerastes-annotation_reserved_library @ L10
// mode: c23, c++20
// twin: tests/vlibc/string_strlen_sites.c
// Pins: 0075 item 15 and 0046 item 6: a user definition of `strlen`, a standard name vlibc's <string.h> declares with a contract, is refused at the definition ("a program cannot define it"): the contract of the six comes only from vlibc's header, and only a vlibc source file defines a vlibc_<name> (a standard name is never definable)
// Pre-registered from record 0075 items 12 to 15 (Part V1) and probed without Silicon on frozen/v1-vlibc (the regeneration hook, 2026-12-16): the tag and the line are those the probe printed
#include <string.h>
#include <cerastes.h>
#include <stddef.h>

size_t strlen(const char *s)  // <- here
{
  size_t n = 0;
  while (s[n] != 0)
  {
    n = n + 1;
  }
  return n;
}

int f(int x)
    CERASTES_REQUIRES(0 <= x && x <= 10)
{
  return x;
}
