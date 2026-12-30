// expect: error unsequenced @ L85
// expect: error unsequenced @ L92
// expect: error unsequenced @ L99
// expect: error unsequenced @ L106
// expect: error unsequenced @ L113
// expect: error unsequenced @ L120
// expect: error permission @ L127
// mode: c23, c++20
// twin: tests/memory/array_rows_param_depth3_seq_forward.c
// Pins: the forwarded call keeps the conflict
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

int bad_fw_wm_cell(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 1)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n))
{
  return wm(a, n) + a[1][1][2];
}

int bad_fw_wm_cell_sym(int a[][2][3], int n, int i, int j, int l)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 1 && 0 <= i && i < n && 0 <= j && j < 2 && 0 <= l && l < 3)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n))
{
  return wm(a, 1) + a[i][j][l];
}

int bad_fw_wm_ws(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 1)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n))
{
  return wm(a, n) + ws(a[1][1], 3);
}

int bad_fw_wm_wc(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 1)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n))
{
  return wm(a, n) + wc(&a[0][1][2]);
}

int bad_fw_wm_wm(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 1)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n))
{
  return wm(a, n) + wm(a, 1);
}

int bad_fw_rm_wm(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 1)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n))
{
  return rm(a, n) + wm(a, 1);
}

int bad_fw_reads_two(int a[][2][3], int n, int b[][2][3], int m)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && cerastes_reads_range(b, m) && n > 0 && m > 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && cerastes_reads_range(b, m))
{
  return wm(a, n) + wm(b, m);
}
