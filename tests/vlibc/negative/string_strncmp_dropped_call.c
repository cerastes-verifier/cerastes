// expect: error postcondition @ L14
// mode: c23, c++20
// twin: tests/vlibc/string_strncmp_call.c
// Pins: `same_first` without its call of `strncmp`: a result of 0 no longer implies that the first characters are equal, so the claim rests on `strncmp`'s `ensures` (as string_strcmp_string_dropped_call.c)
// Pre-registered before any run of this file: postcondition at the `return`
#include <string.h>
#include <cerastes.h>
#include <stddef.h>

int same_first(const char *a, const char *b, size_t n)
    CERASTES_REQUIRES(cerastes_string(a) && cerastes_string(b) && 1 <= n && n <= cerastes_strlen(a) && n <= cerastes_strlen(b))
    CERASTES_ENSURES(r, cerastes_string(a) && cerastes_string(b) && (r != 0 || a[0] == b[0]))
{
  return 0;
}
