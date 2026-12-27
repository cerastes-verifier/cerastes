// expect: error postcondition @ L13
// mode: c23, c++20
// twin: tests/memory/const_arr_typedef_reader.c
// Pins: a sum over a `const` array reached through a typedef claimed one short
#include <cerastes.h>
#include <stddef.h>
typedef const int T3[3];
static T3 K = {1, 2, 3};

int use(void)
    CERASTES_ENSURES(r, r == 5)
{
  return K[0] + K[1] + K[2];  // <- here
}
