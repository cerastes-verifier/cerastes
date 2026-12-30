// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: two places paired through a forwarding function, and two `reads` places of ranges over matrices that may be the same
// Pre-registered (M4.8 session 1, pairs) from the outcomes that audit A3 of M4.5e1e2 measured for its probe p1c_forward.c, before this file's first run

#include <cerastes.h>

struct S
{
  int x;
  int y;
};

int g_mc(int a[][2][3], int n, int *q)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && cerastes_owns(*q) && n > 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && cerastes_owns(*q) && a[0][1][2] == 1 && *q == 2 && r == 0)
{
  (void)n;
  a[0][1][2] = 1;
  *q = 2;
  return 0;
}

int g_ms(int a[][2][3], int n, int *p, int m)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && cerastes_owns_range(p, m) && n > 0 && m > 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && cerastes_owns_range(p, m) && a[0][1][2] == 1 && p[0] == 2 && r == 0)
{
  (void)n;
  (void)m;
  a[0][1][2] = 1;
  p[0] = 2;
  return 0;
}

int g_mr(int a[][2][3], int n, int b[][3], int m)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && cerastes_owns_range(b, m) && n > 0 && m > 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && cerastes_owns_range(b, m) && a[0][1][2] == 1 && b[0][2] == 2 && r == 0)
{
  (void)n;
  (void)m;
  a[0][1][2] = 1;
  b[0][2] = 2;
  return 0;
}

int g_mm(int a[][2][3], int n, int b[][2][3], int m)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && cerastes_owns_range(b, m) && n > 0 && m > 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && cerastes_owns_range(b, m) && a[0][1][2] == 1 && b[0][1][2] == 2 && r == 0)
{
  (void)n;
  (void)m;
  a[0][1][2] = 1;
  b[0][1][2] = 2;
  return 0;
}

int g_mst(int a[][2][3], int n, struct S *s)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && cerastes_owns(*s) && n > 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && cerastes_owns(*s) && a[0][1][2] == 1 && s->y == 2 && r == 0)
{
  (void)n;
  a[0][1][2] = 1;
  s->y = 2;
  return 0;
}

int g_msr(int a[][2][3], int n, struct S *s, int m)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && cerastes_owns_range(s, m) && n > 0 && m > 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && cerastes_owns_range(s, m) && a[0][1][2] == 1 && s[0].y == 2 && r == 0)
{
  (void)n;
  (void)m;
  a[0][1][2] = 1;
  s[0].y = 2;
  return 0;
}

int g_mr_ro(int a[][2][3], int n, int b[][3], int m)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_owns_range(b, m) && n > 0 && m > 0)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && cerastes_owns_range(b, m) && b[0][2] == 2 && r == a[0][1][2])
{
  (void)n;
  (void)m;
  b[0][2] = 2;
  return a[0][1][2];
}

int g_mr_or(int a[][2][3], int n, int b[][3], int m)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && cerastes_reads_range(b, m) && n > 0 && m > 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && cerastes_reads_range(b, m) && a[0][1][2] == 1 && r == b[0][2])
{
  (void)n;
  (void)m;
  a[0][1][2] = 1;
  return b[0][2];
}

int g_mr_rr(int a[][2][3], int n, [[maybe_unused]] int b[][3], int m)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, m) && n > 0 && m > 0)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && cerastes_reads_range(b, m) && r == a[0][1][2])
{
  (void)n;
  (void)m;
  return a[0][1][2];
}

int g_mm_rr(int a[][2][3], int n, [[maybe_unused]] int b[][2][3], int m)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, m) && n > 0 && m > 0)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && cerastes_reads_range(b, m) && r == a[0][1][2])
{
  (void)n;
  (void)m;
  return a[0][1][2];
}

int g_mc_rr(int a[][2][3], int n, int *q)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads(*q) && n > 0)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && cerastes_reads(*q) && r == a[0][1][2])
{
  (void)n;
  (void)q; return a[0][1][2];
}

int g_mc_ro(int a[][2][3], int n, int *q)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_owns(*q) && n > 0)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && cerastes_owns(*q) && *q == 2 && r == a[0][1][2])
{
  (void)n;
  *q = 2;
  return a[0][1][2];
}

int g_mc_or(int a[][2][3], int n, int *q)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && cerastes_reads(*q) && n > 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && cerastes_reads(*q) && a[0][1][2] == 1 && r == *q)
{
  (void)n;
  a[0][1][2] = 1;
  return *q;
}

int ok_fw_mc(int a[][2][3], int n, int *q)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && cerastes_owns(*q) && n > 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && cerastes_owns(*q) && r == 0)
{
  return g_mc(a, n, q);
}

int ok_fw_mm(int a[][2][3], int n, int b[][2][3], int m)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && cerastes_owns_range(b, m) && n > 0 && m > 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && cerastes_owns_range(b, m) && r == 0)
{
  return g_mm(a, n, b, m);
}

int ok_fw_mr(int a[][2][3], int n, int b[][3], int m)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && cerastes_owns_range(b, m) && n > 0 && m > 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && cerastes_owns_range(b, m) && r == 0)
{
  return g_mr(a, n, b, m);
}

int ok_fw_ms(int a[][2][3], int n, int *p, int m)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && cerastes_owns_range(p, m) && n > 0 && m > 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && cerastes_owns_range(p, m) && r == 0)
{
  return g_ms(a, n, p, m);
}

int ok_fw_cell_outside(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 1)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && r == 0)
{
  (void)n;
  return g_mc(a, 1, &a[1][1][2]);
}

int ok_fw_scalar_outside(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 1)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && r == 0)
{
  (void)n;
  return g_ms(a, 1, a[1][1], 3);
}

int ok_fw_reads_two(int a[][2][3], int n, int b[][2][3], int m)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, m) && n > 0 && m > 0)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && cerastes_reads_range(b, m))
{
  return g_mm_rr(a, n, b, m);
}

int ok_fw_reads_twice(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && r == a[0][1][2])
    CERASTES_REQUIRES(a[0][1][2] < 100 && a[0][1][2] > -100)
{
  return g_mm_rr(a, n, a, n);
}

int ok_oo_disjoint(int a[][2][3], int n, int b[][3], int m)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && cerastes_owns_range(b, m) && n > 0 && m > 0 && a[0][0][0] == 1)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && cerastes_owns_range(b, m) && r == 1)
{
  (void)n;
  (void)m;
  b[0][0] = 2;
  return a[0][0][0];
}
