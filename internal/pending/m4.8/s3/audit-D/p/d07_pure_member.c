#include <cerastes.h>
struct pt { int x; int y; };
CERASTES_PURE long long sum(const struct pt *p, int n)
    CERASTES_REQUIRES(n >= 0 && n < 100 && cerastes_reads_range(p, n))
    CERASTES_DECREASES(n)
{
  return n == 0 ? 0 : sum(p, n - 1) + p[n - 1].x;
}
