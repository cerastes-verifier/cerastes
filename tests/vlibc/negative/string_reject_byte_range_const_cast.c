// expect: rejected cerastes-byte_range @ L14
// mode: c23, c++20
// twin: tests/vlibc/string_memset_sites.c
// Pins: 0075 item 12 (home M8): `(void *)` of a `const char *` for an owned range would discard the `const`: `byte_range` at the call
// Pre-registered from the S2 list of Audit V1 (record 0075 items 12 and 13), before any run: the rejection at the call [the audit's probe b30: the argument for `__s` of "memset" is a `const char *`: a byte range of a library routine is a pointer to plain `char`]
#include <string.h>
#include <cerastes.h>
#include <stddef.h>

void f(const char *s)
    CERASTES_REQUIRES(cerastes_reads_range(s, 4))
    CERASTES_ENSURES(cerastes_reads_range(s, 4))
{
  memset((void *)s, 0, 4);  // <- here
}
