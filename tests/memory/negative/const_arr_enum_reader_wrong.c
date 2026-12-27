// expect: error postcondition @ L13
// mode: c23, c++20
// twin: tests/memory/const_arr_enum_reader.c
// Pins: a comparison with an element of a `const` array of an enumeration claimed to fail
#include <cerastes.h>
#include <stddef.h>
enum E { X, Y };
static const enum E T[2] = {X, Y};

int use(void)
    CERASTES_ENSURES(r, r == 1)
{
  return (T[0] == X) + (T[1] == Y);  // <- here
}
