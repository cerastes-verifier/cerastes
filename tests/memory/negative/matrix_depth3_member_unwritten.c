// expect: error uninitialized @ L17
// mode: c23, c++20
// twin: tests/memory/matrix_depth3_member_rw.c
// Pins: record 0064 item 13 (Three dimensions, shape (ii): v[i].m[j][l]) and item 6 (the uninitialized flag of a cell): a local array of structures has no initializer, so a cell of another element is uninitialized when read
// Pre-registered from record 0064 item 13 (Three dimensions, shape (ii): v[i].m[j][l]) and the flags of item 6, before any run: each marked line is the one error of its function
#include <cerastes.h>

struct W {
  int n;
  int m[2][2];
};

int f(void)
{
  struct W v[2];
  v[0].m[0][0] = 1;
  return v[1].m[1][1];  // <- here
}
