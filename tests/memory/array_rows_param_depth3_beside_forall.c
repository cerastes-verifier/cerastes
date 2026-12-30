// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: `forall` and a `pure` function beside a range over matrices
// Pre-registered (M4.8 session 1, pairs) from the outcomes that audit A3 of M4.5e1e2 measured for its probe x05_forall_pure_beside.c, before this file's first run

#include <cerastes.h>

CERASTES_PURE bool z(int i, int *p)
{
  return i < 0 || i >= 3 || p[i] == 0;
}

CERASTES_PURE int get(int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
{
  return *p;
}

int ok_forall_beside(int a[][2][3], int n, int *q)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 1 && cerastes_reads_range(q, 3) && cerastes_forall(z, q))
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && cerastes_reads_range(q, 3) && r == 0)
{
  (void)n;
  a[1][1][2] = 5;
  return q[1];
}

int ok_pure_beside(int a[][2][3], int n, int *q)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 1 && cerastes_reads(*q) && get(q) == 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && cerastes_reads(*q) && r == 0)
{
  (void)n;
  a[1][1][2] = 5;
  return *q;
}

int ok_caller_row_as_q(void)
    CERASTES_ENSURES(r, r == 0)
{
  int c[2][2][3] = {};
  int d[2][2][3] = {};
  return ok_forall_beside(d, 2, c[1][1]);
}
