// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a clause over the mutable array of a `reads` place with a `const` member in a contract without a body, beside an application of a `pure` function
// Pre-registered at the join of S15's Part M with M4.5e3's session 4 from Audit J's programs and their run
#include <cerastes.h>
#include <stddef.h>

struct rec {
  const int id;
  int m[4];
};

CERASTES_PURE bool pos_at(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] > 0; }
CERASTES_PURE int first(const int *a, [[maybe_unused]] int n)
    CERASTES_REQUIRES(0 < n && cerastes_reads_range(a, n))
{
  return a[0];
}

void nr(const struct rec *p, int *w)
    CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_owns(*w))
    CERASTES_ENSURES(cerastes_reads(*p) && cerastes_owns(*w) && cerastes_forall(pos_at, p->m, 4) && *w == first(p->m, 4) && p->id > 0);

int rd(void)
{
  struct rec s = {7, {1, 2, 3, 4}};
  int w = 0;
  nr(&s, &w);
  CERASTES_CHECK(w == 1);
  return 0;
}
