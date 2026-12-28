// expect: error postcondition @ L10
// mode: c23, c++20
// twin: tests/scalar/sizeof_string_return.c
// Pins: `sizeof` of a string literal claimed without its terminator
#include <cerastes.h>

int three_or_four(void)
    CERASTES_ENSURES(r, r == 3)
{
  return (int)sizeof("abc");  // <- here
}
