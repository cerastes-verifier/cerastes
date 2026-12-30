// expect: error unsequenced @ L86
// expect: error unsequenced @ L92
// expect: error unsequenced @ L98
// expect: error unsequenced @ L104
// expect: error unsequenced @ L110
// expect: error unsequenced @ L117
// expect: error unsequenced @ L124
// expect: error unsequenced @ L131
// expect: error unsequenced @ L138
// mode: c23, c++20
// twin: tests/memory/array_rows_param_depth3_seq_access.c
// Pins: an unsequenced call beside an access of a cell it writes is refused
// Pre-registered (M4.8 session 1, pairs) from the outcomes that audit A3 of M4.5e1e2 measured for its probe s1c_access.c, before this file's first run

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

int bad_wm_cell_read(void)
{
  int c[2][2][3] = {};
  return wm(c, 2) + c[1][1][2];
}

int bad_wm_cell_read_first(void)
{
  int c[2][2][3] = {};
  return c[0][0][0] + wm(c, 1);
}

int bad_wm_cell_write(void)
{
  int c[2][2][3] = {};
  return wm(c, 2) + (c[1][1][2] = 5);
}

int bad_rm_cell_write(void)
{
  int c[2][2][3] = {};
  return rm(c, 2) + (c[1][0][1] = 5);
}

int bad_wm_cell_incr(void)
{
  int c[2][2][3] = {};
  return wm(c, 2) + c[1][1][2]++;
}

int bad_wm_ptr_read(void)
{
  int c[2][2][3] = {};
  int *q = &c[1][1][2];
  return wm(c, 2) + *q;
}

int bad_wm_rowptr_read(void)
{
  int c[2][2][3] = {};
  int *p = c[1][1];
  return wm(c, 2) + p[1];
}

int bad_rm_ptr_write(void)
{
  int c[2][2][3] = {};
  int *q = &c[1][0][0];
  return rm(c, 2) + (*q = 3);
}

int bad_sym_wm_cell(int i, int j, int l)
    CERASTES_REQUIRES(0 <= i && i < 2 && 0 <= j && j < 2 && 0 <= l && l < 3)
{
  int c[2][2][3] = {};
  return wm(c, 1) + c[i][j][l];
}
