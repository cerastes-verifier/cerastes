// expect: error permission @ L32
// expect: error lifetime @ L36
// expect: error permission @ L43
// mode: c23, c++20
// twin: tests/memory/array_rows_param_depth3_beside_forall.c
// Pins: a wrong claim beside them is refused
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

int bad_forall_only_matrix(int a[][2][3], int n, int *q)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 1 && cerastes_forall(z, q))
    CERASTES_ENSURES(r, cerastes_owns_range(a, n))
{
  (void)n;
  (void)q;
  return 0;
}

int bad_caller_row_inside(void)
{
  int c[2][2][3] = {};
  return ok_forall_beside(c, 2, c[1][1]);
}
