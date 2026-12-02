#include <cerastes.h>

struct P {
  int n;
  int a[3];
};

struct Q {
  int n;
  int a[2];
};

int two(struct P *p, int n, struct Q *q, int m)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && cerastes_owns_range(q, m) && n > 0 && m > 0)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && cerastes_owns_range(q, m) && r == 3)
{
  (void)n;
  (void)m;
  p[0].a[2] = 1;
  q[0].a[1] = 2;
  return p[0].a[2] + q[0].a[1];
}

int caller(void)
    CERASTES_ENSURES(r, r == 3)
{
  struct P v[1] = {{1, {2, 3, 4}}};
  struct Q w[1] = {{1, {2, 3}}};
  return two(v, 1, w, 1);
}
