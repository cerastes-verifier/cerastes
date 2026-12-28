// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a quantifier over the mutable array of a by-value parameter with a `const` member as a loop invariant, the array written in the loop
// Pre-registered at the join of S15's Part M with M4.5e3's session 4 from Audit J's programs and their run
#include <cerastes.h>
#include <stddef.h>

struct rec {
  const int id;
  int m[4];
};

CERASTES_PURE bool pos_at(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] > 0; }

int lp(struct rec s)
    CERASTES_REQUIRES(s.id == 7 && s.m[0] > 0 && s.m[1] > 0 && s.m[2] > 0 && s.m[3] > 0)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && cerastes_forall(pos_at, s.m, 4))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    s.m[i] = 4;
    i = i + 1;
  }
  CERASTES_CHECK(cerastes_forall(pos_at, s.m, 4) && s.id == 7);
  return s.id;
}
