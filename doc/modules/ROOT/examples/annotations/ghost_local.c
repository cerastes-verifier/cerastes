// expect: verified
// expect: native-ok
// mode: c23, c++20
// A ghost local keeps the value a variable had; a check relates it to the variable's later value. The ghost statement is nothing to another compiler.
// Derived from tests/annotations/ghost_int_earlier_value.c.
// tag::source[]
#include <cerastes.h>
#include <stddef.h>

int bump(int x)
    CERASTES_REQUIRES(-100 < x && x < 100)
    CERASTES_ENSURES(r, r == x + 5)
{
  int y = x;
  CERASTES_GHOST(int before = y);
  y = y + 5;
  CERASTES_CHECK(y == before + 5);
  return y;
}
// end::source[]
