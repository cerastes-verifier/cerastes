// expect: error permission @ L12
// mode: c23, c++20
// twin: tests/vlibc/string_strncpy_call.c
// Pins: `strncpy` writes all `n` characters of dest, not only `strlen(src) + 1`: a destination of 4 with `n` of 5 fails `owns_range(dest, n)` at the call
// Pre-registered before any run of this file: permission at the call (as string_memcpy_short_dest.c)
#include <string.h>
#include <cerastes.h>

void copy(void)
{
  char d[4];
  strncpy(d, "abc", 5);
}
