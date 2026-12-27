// expect: error check @ L34
// expect: error check @ L41
// expect: error check @ L48
// expect: error check @ L55
// mode: c23, c++20
// twin: tests/memory/const_arr_init_fold.c
// Pins: a wrong value claimed for each automatic initializer that reads a `const` table: a matrix cell, a member of an element, a matrix member's cell and a lent row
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

static int cell(void)
{
  int v = M[1][2];
  CERASTES_CHECK(v == 5);  // <- here
  return v;
}

static int member(void)
{
  int c = T[1].x;
  CERASTES_CHECK(c == 4);  // <- here
  return c;
}

static int row_member(void)
{
  int w = S.rows[1][0];
  CERASTES_CHECK(w == 10);  // <- here
  return w;
}

int main(void)
{
  int u = second(M[1]);
  CERASTES_CHECK(u == 4);  // <- here
  return u + cell() + member() + row_member();
}
