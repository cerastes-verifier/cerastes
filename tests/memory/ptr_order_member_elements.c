// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0088 item 1a: members of one element are ordered; members of two elements of an array of structures and elements of two matrix rows are undecided; elements of one array stay ordered. The pointers are locals: a written comparison of two constant offsets in one local array is refused (0065 item 1)
// Pre-registered from record 0088 item 1 (draft), before any run of a build with Part P: verifies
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
  int r = 0;
  CERASTES_CHECK(x0 < y0);
  CERASTES_CHECK(y0 > x0);
  CERASTES_CHECK(e0 < e1);
  CERASTES_CHECK(m10 < m12);
  if (x0 < x1) {
    r = 1;
  }
  else {
    r = 2;
  }
  if (m01 < m10) {
    r = r + 1;
  }
  CERASTES_CHECK(r >= 1 && r <= 3);
  (void)!x0;
  (void)!y0;
  (void)!x1;
  (void)!e0;
  (void)!e1;
  (void)!m01;
  (void)!m03;
  (void)!m10;
  (void)!m12;
  (void)!r;
}
