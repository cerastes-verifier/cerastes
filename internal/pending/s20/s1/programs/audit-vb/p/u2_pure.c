#include <cerastes.h>
#include <stddef.h>
#include <stdbool.h>
struct C { char c; char d; };
struct X { int m[2][3]; int n; };
struct M { int m[3]; int n; };
struct P { int x; int y; };
CERASTES_PURE int zeros(const int *a, int n)
    CERASTES_REQUIRES(0 <= n && cerastes_reads_range(a, n))
    CERASTES_ENSURES(r, 0 <= r && r <= n)
    CERASTES_DECREASES(n)
{
  return n == 0 ? 0 : zeros(a, n - 1) + (a[n - 1] == 0 ? 1 : 0);
}
// by a recursive pure function's application over the range
void by_pure(struct M *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && zeros(p->m, 3) == 2)
    CERASTES_ENSURES(cerastes_owns(*p) && zeros(p->m, 3) == 2)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) { p->n = i; i = i + 1; }
}
