// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0086 item 7: the way out of a refused application: the element is read in a clause of its own
// Pre-registered from record 0086 (S19 Part B), before its code
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool ge_value(int i, const int *a, int n, int v)
{
  return !(0 <= i && i < n) || a[i] >= v;
}

int limit[4];

int local_array(void)
    CERASTES_ENSURES(r, r == 0)
{
  int s[4] = {0, 1, 2, 3};
  CERASTES_CHECK(s[0] == 0);
  CERASTES_CHECK(cerastes_forall(ge_value, s, 4, 0));
  return s[0];
}

int parameter(const int *s)
    CERASTES_REQUIRES(cerastes_reads_range(s, 2) && s[0] == 0 && s[1] == 1)
    CERASTES_ENSURES(r, cerastes_reads_range(s, 2) && r == 0)
{
  CERASTES_CHECK(s[0] == 0);
  CERASTES_CHECK(cerastes_forall(ge_value, s, 2, 0));
  return s[0];
}

int global_array(void)
    CERASTES_REQUIRES(cerastes_reads(limit) && limit[0] == 0 && cerastes_forall(ge_value, limit, 4, 0))
    CERASTES_ENSURES(r, cerastes_reads(limit) && r == 0)
{
  CERASTES_CHECK(limit[0] == 0);
  CERASTES_CHECK(cerastes_forall(ge_value, limit, 4, 0));
  return limit[0];
}

int pointer_local(void)
    CERASTES_ENSURES(r, r == 0)
{
  int s[4] = {0, 1, 2, 3};
  const int *p = s;
  CERASTES_CHECK(p[0] == 0);
  CERASTES_CHECK(cerastes_forall(ge_value, p, 4, 0));
  return p[0];
}
