// expect: error check @ L17
// expect: error check @ L24
// mode: c23, c++20
// twin: tests/memory/matrix_depth3_member_init.c
// Pins: record 0064 item 13 (Three dimensions, shape (ii): v[i].m[j][l]) and item 4: a listed cell is its listed value (two, not three) and an unlisted cell is zero (not one): each claim fails at its check
// Pre-registered from record 0064 item 13 (Three dimensions, shape (ii): v[i].m[j][l]) and item 4, before any run: each marked line is the one error of its function
#include <cerastes.h>

struct W {
  int n;
  int m[2][2];
};

int listed(void)
{
  struct W v[2] = {{1, {{2, 3}, {4, 5}}}, {6, {}}};
  CERASTES_CHECK(v[0].m[0][0] == 3);  // <- here
  return v[1].n;
}

int zero_filled(void)
{
  struct W v[2] = {{1, {{2, 3}, {4, 5}}}, {6, {}}};
  CERASTES_CHECK(v[1].m[1][1] == 1);  // <- here
  return v[1].n;
}
