// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: sequencing through a forwarding function
// Pre-registered (M4.8 session 1, pairs) from the outcomes that audit A3 of M4.5e1e2 measured for its probe s1d_forward.c, before this file's first run

#include <cerastes.h>

int wm(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && a[0][1][2] == 7 && r == 0)
{
  (void)n;
  a[0][1][2] = 7;
  return 0;
}

int rm(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && r == a[0][1][2])
{
  (void)n;
  return a[0][1][2];
}

int wr(int b[][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(b, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_owns_range(b, n) && b[0][2] == 8 && r == 0)
{
  (void)n;
  b[0][2] = 8;
  return 0;
}

int rr(int b[][3], int n)
    CERASTES_REQUIRES(cerastes_reads_range(b, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_reads_range(b, n) && r == b[0][2])
{
  (void)n;
  return b[0][2];
}

int ws(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && p[0] == 9 && r == 0)
{
  (void)n;
  p[0] = 9;
  return 0;
}

int rs(int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == p[0])
{
  (void)n;
  return p[0];
}

int wc(int *q)
    CERASTES_REQUIRES(cerastes_owns(*q))
    CERASTES_ENSURES(r, cerastes_owns(*q) && *q == 6 && r == 0)
{
  *q = 6;
  return 0;
}

int rc(int *q)
    CERASTES_REQUIRES(cerastes_reads(*q))
    CERASTES_ENSURES(r, cerastes_reads(*q) && r == *q)
{
  return *q;
}

int ok_fw_wm1_cell(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 1)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n))
{
  (void)n;
  return wm(a, 1) + a[1][1][2];
}

int ok_fw_rm_cell(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && n > 1)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n))
{
  return rm(a, n) - a[0][1][2];
}

int ok_fw_two_owned(int a[][2][3], int n, int b[][2][3], int m)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && cerastes_owns_range(b, m) && n > 0 && m > 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && cerastes_owns_range(b, m))
{
  return wm(a, n) + wm(b, m);
}

int ok_fw_owned_and_cell(int a[][2][3], int n, int *q)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && cerastes_owns(*q) && n > 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && cerastes_owns(*q))
{
  return wm(a, n) + wc(q);
}
