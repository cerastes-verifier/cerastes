// expect: error permission @ L25
// expect: error permission @ L32
// mode: c23, c++20
// twin: tests/memory/const_arr_member_struct.c
// Pins: a store through a written cast into a leaf of a member array of structures and into a matrix member
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

struct item {
  int x;
  int y;
};

struct box {
  struct item it[2];
  int g[2][2];
};

static const struct box B = {{{1, 2}, {3, 4}}, {{5, 6}, {7, 8}}};

void item_y(void)
{
  int *e = (int *)&B.it[1].y;
  *e = 9;  // <- here
}

void cell(void)
{
  int *e;
  e = (int *)&B.g[1][0];
  *e = 9;  // <- here
}

int main(void)
{
  return B.it[0].x - 1;
}
