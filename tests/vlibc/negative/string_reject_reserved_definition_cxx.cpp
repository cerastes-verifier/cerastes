// expect: rejected cerastes-annotation_reserved_library @ L9
// twin: tests/long/vlibc/string_cxx_strcmp.cpp
// Pins: 0075 item 15 and 0046 item 6: the same in C++ with <cstring>: a user definition of `strcmp` at global scope (the declaration is vlibc's extern "C" one) is refused at the definition
// Pre-registered from record 0075 items 12 to 15 (Part V1) and probed without Silicon on frozen/v1-vlibc (the regeneration hook, 2026-12-16): the tag and the line are those the probe printed
#include <cstring>
#include <cerastes.h>
#include <stddef.h>

int strcmp(const char *a, const char *b)  // <- here
{
  (void)a;
  (void)b;
  return 0;
}

int f(int x)
    CERASTES_REQUIRES(0 <= x && x <= 10)
{
  return x;
}
