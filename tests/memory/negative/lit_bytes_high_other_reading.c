// expect: error postcondition @ L12
// mode: c23, c++20
// twin: tests/memory/lit_bytes_high.c
// Pins: the other reading of a byte >= 128: \xff read through plain char is claimed to be 255 (the unsigned reading)
// Pre-registered from record 0075 items 8 and 10 (Part C1), before any run: postcondition at the marked line
#include <cerastes.h>
#include <stddef.h>
int ff(void)
    CERASTES_ENSURES(r, r == 255)
{
  const char *p = "\xff";
  return p[0];  // <- here
}
