#include <cerastes.h>
#include <stdlib.h>
#include <string.h>
struct pt { int x; int y; };
/* memory: "Every member of the array carried: v[k].y kept" */
int a(int n) CERASTES_REQUIRES(1 <= n && n <= 3) CERASTES_ENSURES(r, r == 7)
{
  struct pt v[3] = {{1, 7}, {2, 7}, {3, 7}}; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n) CERASTES_DECREASES(n - i)
  while (i < n) { v[i].x = 0; i = i + 1; }
  return v[1].y;
}
int b(struct pt *p, int n) CERASTES_REQUIRES(2 <= n && n <= 9 && cerastes_owns_range(p, n) && p[1].y == 7) CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == 7)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n) CERASTES_DECREASES(n - i)
  while (i < n) { p[i].x = 0; i = i + 1; }
  return p[1].y;
}
int c(struct pt *p, int n) CERASTES_REQUIRES(2 <= n && n <= 9 && cerastes_owns_range(p, n) && p[0].x == 7) CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == 7)
{
  int i = 1;
  CERASTES_INVARIANT(1 <= i && i <= n) CERASTES_DECREASES(n - i)
  while (i < n) { p[i].x = 0; i = i + 1; }
  return p[0].x;
}
