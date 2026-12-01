// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0064 item 13 (Three dimensions: "a matrix c[i] passed whole to a row parameter", item 13's position (iii)): the matrix c[i] of a local cube int c[2][2][2] (the smallest cube that shows the rule: a call over a fully initialized cube is slow), an int[2][2], is the whole argument of a call whose parameter is int a[][2]: the address of its row 0, with owns_range(a, 2) over its two rows; the callee writes a cell and the caller reads it back by name, and a reads_range(a, 2) callee reads it; one call per function
// Pre-registered from record 0064 item 13 (Three dimensions) and its position (iii), before any run: verifies
#include <cerastes.h>

void fill(int a[][2])
    CERASTES_REQUIRES(cerastes_owns_range(a, 2))
    CERASTES_ENSURES(cerastes_owns_range(a, 2) && a[1][1] == 7)
{
  a[1][1] = 7;
}

int get(int a[][2])
    CERASTES_REQUIRES(cerastes_reads_range(a, 2))
    CERASTES_ENSURES(r, cerastes_reads_range(a, 2) && r == a[1][1])
{
  return a[1][1];
}

int use_write(int i)
    CERASTES_REQUIRES(0 <= i && i < 2)
    CERASTES_ENSURES(r, r == 7)
{
  int c[2][2][2] = {};
  fill(c[i]);
  return c[i][1][1];
}

int use_read(int i)
    CERASTES_REQUIRES(0 <= i && i < 2)
    CERASTES_ENSURES(r, r == 0)
{
  int c[2][2][2] = {};
  return get(c[i]);
}
