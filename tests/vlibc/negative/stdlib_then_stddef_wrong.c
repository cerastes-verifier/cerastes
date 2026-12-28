// expect: error postcondition @ L14
// mode: c23, c++20
// twin: tests/vlibc/stdlib_then_stddef.c
// Pins: 0083 item 4 (c): the twin claims that offsetof is still missing
// Pre-registered from record 0083 "Tests" item 4, before any run of this file: postcondition at the `return 1`
#include <stdlib.h>
#include <stddef.h>
#include <cerastes.h>

int which(void)
    CERASTES_ENSURES(r, r == 0)
{
#ifdef offsetof
  return 1;  // <- here
#else
  return 0;
#endif
}
