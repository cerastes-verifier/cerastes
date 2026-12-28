// expect: error postcondition @ L13
// mode: c23, c++20
// twin: tests/vlibc/header_name_included_after_shim.c
// Pins: record 0083 item 10: the verified claim of the positive rests on the arm that both builds take (`CERASTES_H` is defined): the claim of the other arm is false.
// Pre-registered from record 0083 item 10 before edg-backend-B's rule stood.
#include <stdlib.h>
#include <cerastes.h>

int arm(void)
    CERASTES_ENSURES(r, r == 2)
{
#ifdef CERASTES_H
  return 1;
#else
  return 2;
#endif
}
