// expect: error postcondition @ L15
// mode: c23, c++20
// twin: tests/memory/const_arr_struct_reader.c
// Pins: a sum of members of a `const` array of structures claimed one short
#include <cerastes.h>
#include <stddef.h>
struct P {
  int a;
};
static const struct P Q[2] = {{1}, {2}};

int use(void)
    CERASTES_ENSURES(r, r == 2)
{
  return Q[0].a + Q[1].a;  // <- here
}
