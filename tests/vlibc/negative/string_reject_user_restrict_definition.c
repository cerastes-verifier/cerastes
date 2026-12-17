// expect: rejected cerastes-unsupported_annotation @ L10
// c-only: C spelling (`restrict`); the C++ run is string_cxx_reject_user_restrict.cpp
// twin: tests/vlibc/string_memcpy_sites.c
// Pins: 0075 item 13 (S2 of Audit V1): a user's own routine defined with `restrict` parameters in a unit that includes `<string.h>` is refused at the definition (decision 0064 item 19), as without the header: item 13 reads `restrict` of trusted library routines only
// Pre-registered from the S2 list of Audit V1 (record 0075 items 12 and 13), before any run: Pre-registered: unsupported_annotation at the definition [the audit's probe a12: the parameters `d`, `s` of "h" are `restrict`]
#include <string.h>
#include <cerastes.h>
#include <stddef.h>

void h(char *restrict d, const char *restrict s, size_t n)  // <- here
    CERASTES_REQUIRES(cerastes_owns_range(d, n) && cerastes_reads_range(s, n))
    CERASTES_ENSURES(cerastes_owns_range(d, n) && cerastes_reads_range(s, n))
{
  memcpy(d, s, n);
}
