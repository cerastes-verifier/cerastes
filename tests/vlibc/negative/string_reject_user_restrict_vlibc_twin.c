// expect: rejected cerastes-unsupported_annotation @ L16
// c-only: C spelling (`restrict`); the C++ run is string_cxx_reject_user_restrict.cpp
// twin: tests/vlibc/string_memcmp_sites.c
// Pins: 0075 item 13 (B1 of Audit V1): the program's own `restrict` redeclaration of the `vlibc_memcmp` twin (vlibc's own name for the routine) is refused at the call, like the standard name's
// Pre-registered from the S2 list of Audit V1 (record 0075 items 12 and 13), before any run: Pre-registered for the fix of B1 (audit a20): unsupported_annotation at the call [the v1c build's probe of the audit's a20: the parameters of "vlibc_memcmp" are `restrict`: cerastes does not model `restrict` (decision 0064 item 19)]
#include <string.h>
#include <cerastes.h>
#include <stddef.h>

int vlibc_memcmp(const void *restrict a, const void *restrict b, size_t n);

int g(const char *d, size_t n)
    CERASTES_REQUIRES(cerastes_reads_range(d, n))
    CERASTES_ENSURES(r, cerastes_reads_range(d, n) && r == 0)
{
  return vlibc_memcmp(d, d, n);  // <- here
}
