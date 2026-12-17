// expect: rejected cerastes-string @ L13
// mode: c23, c++20
// twin: tests/vlibc/string_memcpy_sites.c
// Pins: 0075 items 8 and 12: a string literal as the source of `memcpy` is the front end's one folded constant, refused with the tag `string` at the call (not `byte_range`)
// Pre-registered from the S2 list of Audit V1 (record 0075 items 12 and 13), before any run: the rejection at the call [the audit's probe b33: ]
#include <string.h>
#include <cerastes.h>
#include <stddef.h>

void f(void)
{
  char d[4];
  memcpy(d, "abc", 4);  // <- here
}
