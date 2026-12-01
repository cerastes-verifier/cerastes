// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0064 item 13 (Three dimensions, shape (ii): v[i].m[j][l]) and items 8 and 10: a loop over the array of structures whose body writes v[i].m[1][0]; a cell the loop does not write is kept by the loop's own invariant conjunct (a read of v[0].m[1][1] in the invariant holds at entry and at the back edge); and the cell is read in a measure
// Pre-registered from record 0064 item 13 (Three dimensions, shape (ii): v[i].m[j][l]) and items 8 and 10 (a written-cell-free loop keeps the flags and the values the invariant states), before any run: verifies
#include <cerastes.h>

struct W {
  int n;
  int m[2][2];
};

int fill(void)
    CERASTES_ENSURES(r, r == 2)
{
  struct W v[2] = {{0, {{0, 0}, {0, 0}}}, {0, {{0, 0}, {0, 0}}}};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    v[i].m[1][0] = i;
    i = i + 1;
  }
  return i + v[1].m[0][0] * 0;
}

int keeps(void)
    CERASTES_ENSURES(r, r == 2)
{
  struct W v[2] = {{0, {{0, 0}, {0, 0}}}, {0, {{0, 0}, {0, 0}}}};
  v[0].m[1][1] = 7;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_INVARIANT(v[0].m[1][1] == 7)
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    v[1].m[0][i] = 0;
    i = i + 1;
  }
  return v[0].m[1][1] - 5;
}

int measure(void)
    CERASTES_ENSURES(r, r == 2)
{
  struct W v[2] = {{0, {{0, 0}, {0, 0}}}, {0, {{0, 0}, {0, 0}}}};
  v[0].m[1][1] = 2;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_INVARIANT(v[0].m[1][1] == 2)
  CERASTES_DECREASES(v[0].m[1][1] - i)
  while (i < 2) {
    v[1].m[0][i] = 0;
    i = i + 1;
  }
  return v[0].m[1][1];
}
