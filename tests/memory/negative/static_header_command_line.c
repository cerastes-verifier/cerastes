// expect: rejected cerastes-unsupported_annotation @ L13
// mode: c23, c++20
// verify-options: -DWHICH_SLOT=slot
// twin: tests/memory/static_header_own_tick.c
// Pins: record 0076 item 8, question 841: a name that the command line's macro writes has no position in this file: it counts as outside
// Drafted from record 0076 item 8 (question 841) before its code, and run on it
#include <cerastes.h>
#include <stddef.h>

static int slot;

int *where(void)
    CERASTES_ENSURES(r, r == &WHICH_SLOT)  // <- here
{
  return &slot;
}
