// expect: error permission @ L21
// expect: error lifetime @ L31
// mode: c23, c++20
// twin: tests/memory/matrix_depth3_member_address.c
// Pins: record 0064 item 13 (Three dimensions, shape (ii): v[i].m[j][l]) and items 5 and 8 (the scope exit): a pointer to a cell, and a pointer to a row, of an array of structures that ended with its block: the read through the cell pointer is permission (the object it points to may have ended), the row pointer's use is lifetime
// Pre-registered from record 0064 item 13 (Three dimensions, shape (ii): v[i].m[j][l]) and items 5 and 8; the two categories were measured on the audit probes bad_lifetime_cell_kept and bad_lifetime_row_kept, before any run: each marked line is the error of its function (a line with two categories has both)
#include <cerastes.h>

struct W {
  int n;
  int m[2][2];
};

int cell_kept(void)
{
  int *q;
  {
    struct W v[2] = {};
    q = &v[1].m[1][1];
  }
  return *q;  // <- here
}

int row_kept(void)
{
  int *q;
  {
    struct W v[2] = {};
    q = v[1].m[1];
  }
  return q[0];  // <- here
}
