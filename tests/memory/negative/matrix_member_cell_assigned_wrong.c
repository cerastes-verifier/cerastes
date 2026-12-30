// expect: error check @ L20
// mode: c23, c++20
// twin: tests/memory/matrix_member_cell_assigned.c
// Pins: the cell that the assignment reads has its listed value, four, so a claim of three is refused
// Pre-registered (M4.8 session 1, pairs) before this file's first run: 1 error, `check` at the marked line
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
  // the listed value is four
  CERASTES_CHECK(v == 3);  // <- here
  return v - 4;
}
