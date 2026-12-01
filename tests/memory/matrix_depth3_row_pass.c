// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0064 items 13 (Three dimensions: "a row c[i][j] used as a pointer and passed to a range callee") and 8: a row c[i][j] of a local cube int c[2][2][2] (the smallest cube that shows the rule: a call over a fully initialized cube is slow) is the row's decay (the first and second bound strictly inside, then a pointer to the row's cell 0, a valid int * by the length facts): it is passed to an owns_range(q, 2) callee that writes the two cells and to a reads_range(q, 2) callee, one call per function, and the cells are read back by name (the written cell, and the zero the reads callee returns)
// Pre-registered from record 0064 item 13 (Three dimensions) and item 8, before any run: verifies
#include <cerastes.h>

void setrow(int *q)
    CERASTES_REQUIRES(cerastes_owns_range(q, 2))
    CERASTES_ENSURES(cerastes_owns_range(q, 2) && q[0] == 1 && q[1] == 2)
{
  q[0] = 1;
  q[1] = 2;
}

int middle(int *q)
    CERASTES_REQUIRES(cerastes_reads_range(q, 2))
    CERASTES_ENSURES(r, cerastes_reads_range(q, 2) && r == q[1])
{
  return q[1];
}

int use_write(int i, int j)
    CERASTES_REQUIRES(0 <= i && i < 2 && 0 <= j && j < 2)
    CERASTES_ENSURES(r, r == 2)
{
  int c[2][2][2] = {};
  setrow(c[i][j]);
  return c[i][j][1];
}

int use_read(int i, int j)
    CERASTES_REQUIRES(0 <= i && i < 2 && 0 <= j && j < 2)
    CERASTES_ENSURES(r, r == 0)
{
  int c[2][2][2] = {};
  return middle(c[i][j]);
}
