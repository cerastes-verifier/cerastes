// expect: rejected cerastes-unsupported_annotation @ L18
// c-only: C spelling (`restrict`); the C++ run is string_cxx_reject_user_restrict.cpp
// twin: tests/vlibc/string_memcpy_sites.c
// Pins: 0075 item 13 (S2 of Audit V1): a user's own routine declared (no body) with `restrict` parameters and called is refused at the call (decision 0064 item 19), beside `<string.h>`
// Pre-registered from the S2 list of Audit V1 (record 0075 items 12 and 13), before any run: Pre-registered: unsupported_annotation at the call [the audit's probe a11]
#include <string.h>
#include <cerastes.h>
#include <stddef.h>

void h(char *restrict d, const char *restrict s, size_t n)
    CERASTES_REQUIRES(cerastes_owns_range(d, n) && cerastes_reads_range(s, n))
    CERASTES_ENSURES(cerastes_owns_range(d, n) && cerastes_reads_range(s, n));

void f(void)
{
  char a[4] = {1, 2, 3, 4};
  char b[4];
  h(b, a, 4);  // <- here
}
