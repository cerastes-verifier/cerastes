// expect: error unsequenced @ L97
// expect: error unsequenced @ L103
// expect: error unsequenced @ L109
// expect: error unsequenced @ L115
// expect: error unsequenced @ L121
// expect: error unsequenced @ L127
// expect: error unsequenced @ L133
// expect: error unsequenced @ L139
// expect: error unsequenced @ L145
// expect: error unsequenced @ L151
// expect: error unsequenced @ L157
// expect: error unsequenced @ L163
// expect: error unsequenced @ L169
// expect: error unsequenced @ L175
// expect: error unsequenced @ L181
// expect: error unsequenced @ L187
// expect: error unsequenced @ L193
// expect: error unsequenced @ L199
// expect: error unsequenced @ L205
// expect: error unsequenced @ L212
// expect: error unsequenced @ L219
// mode: c23, c++20
// twin: tests/memory/array_rows_param_depth3_sequencing.c
// Pins: the same pairs when they may reach one cell in an order C leaves unspecified: unsequenced at the return (a range over matrices against a range over rows, scalars or a cell, with each starting point, own/own, own/read and read/own, symbolic counts and indexes); audit round A3 finding 2: nothing stands behind a sequencing row, and a mutant of the matrix-against-rows branch of leaf_ranges_disjoint survived the whole self-test (wm(c, 2) + wr(c[1], 2) verified under it) Rows, one per function: bad_wm_wm: unsequenced at L97; bad_wm_wm_overlap: unsequenced at L103; bad_wm_rm: unsequenced at L109; bad_rm_wm: unsequenced at L115; bad_wm_wr: unsequenced at L121; bad_wr_wm: unsequenced at L127; bad_wm_wr0: unsequenced at L133; bad_wm_rr: unsequenced at L139; bad_rm_wr: unsequenced at L145; bad_wm_ws: unsequenced at L151; bad_wm_ws_mid: unsequenced at L157; bad_wm_ws_last: unsequenced at L163; bad_ws_wm: unsequenced at L169; bad_wm_rs: unsequenced at L175; bad_rm_ws: unsequenced at L181; bad_wm_wc: unsequenced at L187; bad_wc_wm: unsequenced at L193; bad_wm_rc: unsequenced at L199; bad_rm_wc: unsequenced at L205; bad_sym_wm_wr: unsequenced at L212; bad_sym_wm_wc: unsequenced at L219.
// Pre-registered from record 0064 item 13 (Three dimensions: sequencing keys and rows hold every index of the path) and item 11 and from audit round A3's measured output of s1/s1a_calls.c and s1/s1b_calls2.c (the category at the marked line, both modes, snapshot c260a8b0), before any run on the joined build j3: one error per function, at its marked line.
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

int bad_wm_wm(void)
{
  int c[2][2][3] = {};
  return wm(c, 2) + wm(c, 2);  // <- here
}

int bad_wm_wm_overlap(void)
{
  int c[2][2][3] = {};
  return wm(c, 2) + wm(c, 1);  // <- here
}

int bad_wm_rm(void)
{
  int c[2][2][3] = {};
  return wm(c, 2) + rm(c, 2);  // <- here
}

int bad_rm_wm(void)
{
  int c[2][2][3] = {};
  return rm(c, 2) + wm(c, 1);  // <- here
}

int bad_wm_wr(void)
{
  int c[2][2][3] = {};
  return wm(c, 2) + wr(c[1], 2);  // <- here
}

int bad_wr_wm(void)
{
  int c[2][2][3] = {};
  return wr(c[1], 2) + wm(c, 2);  // <- here
}

int bad_wm_wr0(void)
{
  int c[2][2][3] = {};
  return wm(c, 1) + wr(c[0], 1);  // <- here
}

int bad_wm_rr(void)
{
  int c[2][2][3] = {};
  return wm(c, 2) + rr(c[1], 2);  // <- here
}

int bad_rm_wr(void)
{
  int c[2][2][3] = {};
  return rm(c, 2) + wr(c[1], 1);  // <- here
}

int bad_wm_ws(void)
{
  int c[2][2][3] = {};
  return wm(c, 2) + ws(c[1][1], 3);  // <- here
}

int bad_wm_ws_mid(void)
{
  int c[2][2][3] = {};
  return wm(c, 2) + ws(&c[1][1][1], 2);  // <- here
}

int bad_wm_ws_last(void)
{
  int c[2][2][3] = {};
  return wm(c, 2) + ws(&c[1][1][2], 1);  // <- here
}

int bad_ws_wm(void)
{
  int c[2][2][3] = {};
  return ws(c[0][0], 3) + wm(c, 1);  // <- here
}

int bad_wm_rs(void)
{
  int c[2][2][3] = {};
  return wm(c, 2) + rs(c[1][1], 3);  // <- here
}

int bad_rm_ws(void)
{
  int c[2][2][3] = {};
  return rm(c, 2) + ws(c[1][1], 3);  // <- here
}

int bad_wm_wc(void)
{
  int c[2][2][3] = {};
  return wm(c, 2) + wc(&c[1][1][2]);  // <- here
}

int bad_wc_wm(void)
{
  int c[2][2][3] = {};
  return wc(&c[0][0][0]) + wm(c, 1);  // <- here
}

int bad_wm_rc(void)
{
  int c[2][2][3] = {};
  return wm(c, 2) + rc(&c[1][1][2]);  // <- here
}

int bad_rm_wc(void)
{
  int c[2][2][3] = {};
  return rm(c, 2) + wc(&c[1][1][2]);  // <- here
}

int bad_sym_wm_wr(int n, int i)
    CERASTES_REQUIRES(1 <= n && n <= 2 && 0 <= i && i < 2)
{
  int c[2][2][3] = {};
  return wm(c, n) + wr(c[i], 2);  // <- here
}

int bad_sym_wm_wc(int n, int i, int j, int l)
    CERASTES_REQUIRES(1 <= n && n <= 2 && 0 <= i && i < 2 && 0 <= j && j < 2 && 0 <= l && l < 3)
{
  int c[2][2][3] = {};
  return wm(c, n) + wc(&c[i][j][l]);  // <- here
}
