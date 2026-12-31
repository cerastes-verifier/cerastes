// right
#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };
int peek(const struct P *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 < n) CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == p[0].x) { return p[0].x; }
void fill(struct P *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 < n) CERASTES_ENSURES(cerastes_owns_range(p, n)) { p[0].x = 4; }
void set(int *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(cerastes_owns(*p)) { *p = 4; }
struct P big[1000];
void h(size_t a) CERASTES_REQUIRES(cerastes_owns(big) && 5 <= a && a <= 1000) CERASTES_ENSURES(cerastes_owns(big) && big[4].x == cerastes_old(big[4].x) && big[0].y == cerastes_old(big[0].y))
{
  size_t i = a;
  CERASTES_INVARIANT(5 <= i && i <= 1002)
  CERASTES_DECREASES(1002 - i)
  while (i < 1000) { big[i].x = 7; big[i].y = big[4].x; i += 3; }
}
