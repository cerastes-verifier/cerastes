// expect: error postcondition @ L14
// mode: c23, c++20
// twin: tests/memory/lit_libc_memcpy_from_literal.c
// Pins: the second byte copied from "abc" is claimed to be 99
// Pre-registered from record 0075 items 8, 10 and 12 (Part C1), before any run: postcondition at the marked line
#include <string.h>
#include <cerastes.h>
#include <stddef.h>
int copy(void)
    CERASTES_ENSURES(r, r == 99)
{
  char buf[4];
  memcpy(buf, "abc", 4);
  return buf[1];  // <- here
}
