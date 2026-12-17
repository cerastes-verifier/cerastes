// expect: rejected cerastes-byte_range @ L15
// mode: c23, c++20
// twin: tests/vlibc/string_memset_sites.c
// Pins: 0075 item 12 (home M8): the address of a structure for a byte range (`memset(&s, 1, sizeof s)`): `byte_range` at the call; the byte view of a struct's padding is not modeled
// Pre-registered from the S2 list of Audit V1 (record 0075 items 12 and 13), before any run: the rejection at the call [the audit's probe b04, c14: the argument for `__s` of "memset" is a `struct S *`: a byte range of a library routine is a pointer to plain `char`]
#include <string.h>
#include <cerastes.h>
#include <stddef.h>

struct S { int a; char c; };

void f(void)
{
  struct S s = {0, 0};
  memset(&s, 1, sizeof s);  // <- here
}
