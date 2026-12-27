// expect: error out-of-bounds @ L13
// mode: c23, c++20
// twin: tests/vlibc/string_strncmp_call.c
// Pins: `strncmp`'s contract asks for terminated strings, more than C23 7.26.4.4 does: an array of exactly `n` characters with no terminator, which C23 allows, is refused at the call (fail closed; the header says so)
// Pre-registered before any run of this file: out-of-bounds at the call (as string_strlen_unterminated.c)
#include <string.h>
#include <cerastes.h>
#include <stddef.h>

int same(void)
{
  char a[3] = {'a', 'b', 'c'};
  return strncmp(a, "abc", 3);
}
