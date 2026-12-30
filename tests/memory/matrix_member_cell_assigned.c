// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a cell of a global structure's matrix member is read by an assignment: the positive side of the refused
// initializer form negative/matrix_member_cell_initializer_c.c (R10, question 2209)
// Pre-registered (M4.8 session 1, pairs) from a probe of this program on the frozen base, before this file's first run
#include <cerastes.h>

struct grid {
  int n;
  int g[2][2];
};

static struct grid S = {0, {{1, 2}, {3, 4}}};

int main(void)
{
  int v = 0;
  v = S.g[1][1];
  return v - 4;
}
