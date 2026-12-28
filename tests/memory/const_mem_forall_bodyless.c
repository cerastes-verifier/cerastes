// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a clause over the mutable array of a structure with a `const` member in a contract without a body: of a local
// Pre-registered at the join of S15's Part M with M4.5e3's session 4 from Audit J's programs and their run
#include <cerastes.h>
#include <stddef.h>

struct rec {
  const int id;
  int m[4];
};

CERASTES_PURE bool pos_at(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] > 0; }

void n(struct rec *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && p->id == cerastes_old(p->id) && cerastes_forall(pos_at, p->m, 4));

int loc(void)
{
  struct rec s = {7, {-1, 2, 3, 4}};
  n(&s);
  CERASTES_CHECK(cerastes_forall(pos_at, s.m, 4) && s.id == 7);
  return 0;
}
