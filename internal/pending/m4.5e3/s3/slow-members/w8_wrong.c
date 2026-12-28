#include <cerastes.h>
#include <stddef.h>

struct W { int m0; int m1; int m2; int m3; int m4; int m5; int m6; int m7; };

CERASTES_PURE bool all_nonneg(int k, const struct W *p, int n)
{
  return !(0 <= k && k < n) || (p[k].m0 >= 0 && p[k].m1 >= 0 && p[k].m2 >= 0 && p[k].m3 >= 0 && p[k].m4 >= 0 && p[k].m5 >= 0 && p[k].m6 >= 0 && p[k].m7 >= 0);
}

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  struct W v[2];
  v[0].m0 = 1;
  v[0].m1 = 1;
  v[0].m2 = 1;
  v[0].m3 = 1;
  v[0].m4 = 1;
  v[0].m5 = 1;
  v[0].m6 = 1;
  v[0].m7 = 1;
  v[1].m0 = 1;
  v[1].m1 = 1;
  v[1].m2 = 1;
  v[1].m3 = 1;
  v[1].m4 = 1;
  v[1].m5 = 1;
  v[1].m6 = 1;
  v[1].m7 = -1;
  CERASTES_CHECK(cerastes_forall(all_nonneg, v, 2));
  return 0;
}
