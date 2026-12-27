// expect: error out-of-bounds @ L14
// mode: c23, c++20
// twin: tests/vlibc/string_strncpy_call.c
// Pins: `strncpy`'s contract claims no terminator when `n <= strlen(src)`: `strlen` of a copy of the first three characters is refused at the call
// Pre-registered before any run of this file: out-of-bounds at the call of `strlen` (no function's `ensures` depends on it)
#include <string.h>
#include <cerastes.h>
#include <stddef.h>

void copy(void)
{
  char d[3];
  strncpy(d, "abc", 3);
  strlen(d);
}
