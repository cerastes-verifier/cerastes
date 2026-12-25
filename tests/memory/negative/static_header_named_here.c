// expect: rejected cerastes-unsupported_annotation @ L12
// mode: c23, c++20
// twin: tests/memory/static_header_own_tick.c
// Pins: record 0076 item 8, question 841: the contract is written in this file, the `static` it names is the header's
// Drafted from record 0076 item 8 (question 841) before its code, and run on it
#include <cerastes.h>
#include <stddef.h>

#include "../headers/static_header_named_here.h"

int *where(void)
    CERASTES_ENSURES(r, r == &slot)  // <- here
{
  return &slot;
}
