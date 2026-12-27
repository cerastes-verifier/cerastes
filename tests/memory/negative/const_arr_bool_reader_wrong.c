// expect: error postcondition @ L12
// mode: c23, c++20
// twin: tests/memory/const_arr_bool_reader.c
// Pins: a sum of the elements of a `const` array of `bool` claimed one too large
#include <cerastes.h>
#include <stddef.h>
static const bool B[2] = {true, false};

int use(void)
    CERASTES_ENSURES(r, r == 2)
{
  return B[0] + B[1];  // <- here
}
