// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 7: automatic initializers that read a `const` table directly, which the C front end folds, give the table's values: a matrix cell, a member of an element, a matrix member's cell and a lent row
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

struct grid {
  int rows[2][2];
};

static const int M[2][3] = {{1, 2, 3}, {4, 5, 6}};
static const struct P T[2] = {{1, 2}, {3, 4}};
static const struct grid S = {{{7, 8}, {9, 10}}};

static int second(const int *p)
    CERASTES_REQUIRES(cerastes_reads_range(p, 3))
    CERASTES_ENSURES(r, cerastes_reads_range(p, 3) && r == p[1])
{
  return p[1];
}

int main(void)
{
  int v = M[1][2];
  int c = T[1].x;
  int w = S.rows[1][0];
  int u = second(M[1]);
  CERASTES_CHECK(v == 6 && c == 3 && w == 9 && u == 5);
  return (v - 6) + (c - 3) + (w - 9) + (u - 5);
}
