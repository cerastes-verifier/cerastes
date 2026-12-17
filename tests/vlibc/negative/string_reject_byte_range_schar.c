// expect: rejected cerastes-byte_range @ L13
// mode: c23, c++20
// twin: tests/vlibc/string_memset_sites.c
// Pins: 0075 item 12 (home M8): `signed char *` for a byte range: only plain `char` (a sibling of string_reject_byte_range_uchar.c): `byte_range` at the call
// Pre-registered from the S2 list of Audit V1 (record 0075 items 12 and 13), before any run: the rejection at the call [the audit's probe b08: the argument for `__s` of "memset" is a `signed char *`: a byte range of a library routine is a pointer to plain `char`]
#include <string.h>
#include <cerastes.h>
#include <stddef.h>

void f(void)
{
  signed char u[4];
  memset(u, 0, 4);  // <- here
}
