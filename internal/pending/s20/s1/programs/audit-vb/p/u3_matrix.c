#include <cerastes.h>
#include <stddef.h>
#include <stdbool.h>
struct C { char c; char d; };
struct X { int m[2][3]; int n; };
struct M { int m[3]; int n; };
struct P { int x; int y; };
int matrix(void) CERASTES_ENSURES(r, r == 11)
{
  struct X t = {{{1, 2, 3}, {4, 5, 6}}, 0};
  int u[2][2][2] = {{{1, 2}, {3, 4}}, {{5, 6}, {7, 8}}};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) { t.n = i; i = i + 1; }
  int *row = t.m[1];
  return row[1] + u[1][0][1];
}
