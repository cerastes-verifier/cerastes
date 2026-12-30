// expect: error check @ L26
// mode: c23, c++20
// twin: tests/memory/ptr_order_member_elements.c
// Pins: 0088 item 1a: one past row 0 is the very address of m[1][0]: never below it
// Pre-registered from record 0088 item 1 (draft), before any run of a build with Part P: one check error
#include <cerastes.h>

struct P {
  int x;
  int y;
};

void elements(void)
{
  struct P ps[2] = {{1, 2}, {3, 4}};
  int m[2][3] = {{1, 2, 3}, {4, 5, 6}};
  int *x0 = &ps[0].x;
  int *y0 = &ps[0].y;
  int *x1 = &ps[1].x;
  struct P *e0 = &ps[0];
  struct P *e1 = &ps[1];
  int *m01 = &m[0][1];
  int *m03 = &m[0][3];
  int *m10 = &m[1][0];
  int *m12 = &m[1][2];
  CERASTES_CHECK(m03 < m10);  // <- here
  (void)!x0;
  (void)!y0;
  (void)!x1;
  (void)!e0;
  (void)!e1;
  (void)!m01;
  (void)!m03;
  (void)!m10;
  (void)!m12;
}
