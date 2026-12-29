// expect: error postcondition @ L15
// mode: c23, c++20
// twin: tests/vlibc/header_name_push_macro_after_include.c
// Pins: record 0083 item 10 (as built): the claim of the positive rests on the arm that both builds take after the push and the pop of the program (`CERASTES_H` is defined): the claim of the other arm is false.
// Pre-registered from record 0083 item 10 before the run.
#include <stdlib.h>
#include <cerastes.h>
#pragma push_macro("CERASTES_H")
#pragma pop_macro("CERASTES_H")

int arm(void)
    CERASTES_ENSURES(r, r == 2)
{
#ifdef CERASTES_H
  return 1;
#else
  return 2;
#endif
}
