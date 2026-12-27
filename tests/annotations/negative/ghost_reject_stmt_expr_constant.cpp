// expect: rejected expr_not_constant @ L10
// mode: c++20
// twin: tests/annotations/ghost_int_earlier_value.c
// Pins: Audit M1 item 2 (closed in the fork: the interpreter refuses to run a spec-only statement): the constant of a `constexpr` local would depend on a ghost write, so a native build (no ghost code) would read 1 where cerastes read 2
#include <cerastes.h>

int f()
    CERASTES_ENSURES(r, r == 2)
{
  constexpr int k = ({ int r = 1; CERASTES_GHOST(r = 2); r; });  // <- here
  return k;
}
