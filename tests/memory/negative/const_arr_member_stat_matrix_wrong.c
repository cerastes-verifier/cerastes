// expect: error check @ L16
// mode: c23, c++20
// twin: tests/memory/const_arr_member_stat_matrix.c
// Pins: a wrong value of a cell of a matrix member of a `static const` structure
#include <cerastes.h>
#include <stddef.h>

struct grid {
  int m[2][2];
};

static const struct grid G = {{{1, 2}, {3, 4}}};

int main(void)
{
  CERASTES_CHECK(G.m[1][1] == 3);  // <- here
  return G.m[1][1];
}
