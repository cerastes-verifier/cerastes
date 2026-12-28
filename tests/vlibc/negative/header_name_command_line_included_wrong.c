// expect: error postcondition @ L15
// mode: c23, c++20
// verify-options: -DARM=vlibc_abs
// twin: tests/vlibc/header_name_command_line_included.c
// Pins: record 0083 item 10: the accepted command-line body is verified as what it names, `vlibc_abs`: the claim of another result is false.
#include <vlibc/stdlib.h>

#ifndef ARM
#define ARM abs
#endif

int arm(void)
    CERASTES_ENSURES(r, r == 2)
{
  return ARM(1);
}
