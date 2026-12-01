// expect: error postcondition @ L25
// mode: c23, c++20
// twin: tests/memory/matrix_depth3_member_through_pointer.c
// Pins: record 0064 item 13 (Three dimensions, shape (ii): v[i].m[j][l]) and question 396: the read of the whole element through the pointer gives the cell the element holds, six, so a result of seven fails the postcondition at the return
// Pre-registered from record 0064 item 13 (Three dimensions, shape (ii): v[i].m[j][l]) and question 396, before any run: each marked line is the error of its function (a line with two categories has both)
#include <cerastes.h>

struct W {
  int n;
  int m[2][2];
};

int read_whole(int i)
    CERASTES_REQUIRES(0 <= i && i < 2)
    CERASTES_ENSURES(r, r == 7)
{
  struct W v[2];
  v[i].n = 0;
  v[i].m[0][0] = 0;
  v[i].m[0][1] = 6;
  v[i].m[1][0] = 0;
  v[i].m[1][1] = 0;
  struct W* p = &v[i];
  struct W t = *p;
  return t.m[0][1];  // <- here
}
