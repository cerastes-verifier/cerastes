// expect: error permission @ L12
// mode: c23, c++20
// twin: tests/vlibc/string_strncpy_call.c
// Pins: `vlibc_strncpy`'s contract is `strncpy`'s: it writes all `n` characters of dest, so a destination of 4 with `n` of 5 fails `owns_range(dest, n)` at the call
// Pre-registered from Audit T's probe (should-fix S1 of M5b's pin move), before any run of this file: permission at the call
#include <vlibc/string.h>
#include <cerastes.h>

void copy(void)
{
  char d[4];
  vlibc_strncpy(d, "abc", 5);
}
