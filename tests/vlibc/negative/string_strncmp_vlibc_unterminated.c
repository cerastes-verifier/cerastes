// expect: error out-of-bounds @ L13
// mode: c23, c++20
// twin: tests/vlibc/string_strncmp_call.c
// Pins: `vlibc_strncmp`'s contract is `strncmp`'s: it asks for terminated strings, so an array of exactly `n` characters with no terminator is refused at the call
// Pre-registered from Audit T's probe (should-fix S1 of M5b's pin move), before any run of this file: out-of-bounds at the call
#include <vlibc/string.h>
#include <cerastes.h>
#include <stddef.h>

int same(void)
{
  char a[3] = {'a', 'b', 'c'};
  return vlibc_strncmp(a, "abc", 3);
}
