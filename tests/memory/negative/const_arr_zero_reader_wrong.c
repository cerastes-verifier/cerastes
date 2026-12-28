// expect: error postcondition @ L13
// mode: c23
// c-only: a const object without an initializer is an error in C++ (#257)
// twin: tests/memory/const_arr_zero_reader.c
// Pins: an element of a `const` array without an initializer claimed not to be zero
#include <cerastes.h>
#include <stddef.h>
static const int Z[3];

int use(void)
    CERASTES_ENSURES(r, r == 1)
{
  return Z[0] + Z[1] + Z[2];  // <- here
}
