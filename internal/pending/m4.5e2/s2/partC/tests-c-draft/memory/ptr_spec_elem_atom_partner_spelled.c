// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 items 8 and 9: the requires atom `owns(p[1])` and the ensures atom `owns(*(p + 1))` are the same element at the same offset, spelled two ways, so they partner
// Pre-registered from record 0065 items 8 to 10 (Part C, session 2 draft), before any run: verifies. UNSURE: same_range_offset compares the two offsets by `vir::same_pure_expr` (`1` in a subscript and `1` in an addition are both `int` constants, expected equal; report 5 section 6 Q5 is about the `long` count of the element atom against a written count `1`, not this)
#include <cerastes.h>

int stay(int *p)
    CERASTES_REQUIRES(cerastes_owns(p[1]))
    CERASTES_ENSURES(r, cerastes_owns(*(p + 1)) && r == 0)
{
  (void)p;
  return 0;
}
