// expect: error postcondition @ L14
// mode: c23, c++20
// twin: tests/vlibc/stdlib_guard_defined.c
// Pins: 0083 item 4 (b): until the row this program verified: vlibc's guard cut the platform's header off for cerastes alone, and the binaries returned 1
// Pre-registered from record 0083 item 4 (b), before any run of this file: postcondition at the `return 1`
#define VLIBC_STDLIB_H
#include <stdlib.h>
#include <cerastes.h>

int which(void)
    CERASTES_ENSURES(r, r == 2)
{
#ifdef EXIT_FAILURE
  return 1;  // <- here
#else
  return 2;
#endif
}
