// expect: error postcondition @ L11
// mode: c23, c++20
// twin: tests/scalar/devnull_include.c
// Pins: question 2143: what follows an include of `/dev/null` is verified as written
#include <cerastes.h>
#include "/dev/null"

int f(void)
    CERASTES_ENSURES(r, r == 2)
{
  return 1;  // <- here
}
