// expect: rejected cerastes-annotation_reserved_library @ L10
// mode: c23, c++20
// twin: tests/vlibc/string_strlen_sites.c
// Pins: 0075 item 15 (0048 item 5): a user definition of `vlibc_strlen`, the reserved vlibc_<name> twin the shim declares with the same contract, is refused at the definition outside a vlibc source file ("vlibc's own function")
// Pre-registered from record 0075 items 12 to 15 (Part V1) and probed without Silicon on frozen/v1-vlibc (the regeneration hook, 2026-12-16): the tag and the line are those the probe printed
#include <string.h>
#include <cerastes.h>
#include <stddef.h>

size_t vlibc_strlen(const char *s)  // <- here
{
  (void)s;
  return 0;
}

int f(int x)
    CERASTES_REQUIRES(0 <= x && x <= 10)
{
  return x;
}
