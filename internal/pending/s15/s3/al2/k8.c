#include <cerastes.h>
struct P { int x; int y; };
static const struct P T[3] = {{1, 2}, {3, 4}, {5, 6}};
int k8(const struct P *p, int n, int i)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 <= n && n <= 3 && 0 <= i && i < 3)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == 100 % T[i].x)
{
  (void)p; (void)n;
  return 100 % T[i].x;
}
