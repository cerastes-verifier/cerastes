// expect: error postcondition @ L15
// c-only: unreachable is a macro of <stddef.h> in C23 only
// twin: tests/vlibc/stdlib_no_unreachable.c
// Pins: 0083 item 4 (c): the twin claims the other arm
// Pre-registered from record 0083 "Tests" item 4, before any run of this file: postcondition at the arm that is taken
#include <stdlib.h>
#include <cerastes.h>

int which(void)
    CERASTES_ENSURES(r, r == 1)
{
#ifdef unreachable
  return 1;
#else
  return 0;  // <- here
#endif
}
