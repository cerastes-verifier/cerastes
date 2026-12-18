// expect: error postcondition @ L12
// mode: c23, c++20
// twin: tests/memory/lit_bytes_escapes.c
// Pins: \n is claimed to read back as 13 (carriage return)
// Pre-registered from record 0075 items 8 and 10 (Part C1), before any run: postcondition at the marked line
#include <cerastes.h>
#include <stddef.h>
int newline(void)
    CERASTES_ENSURES(r, r == 13)
{
  const char *p = "\n";
  return p[0];  // <- here
}
