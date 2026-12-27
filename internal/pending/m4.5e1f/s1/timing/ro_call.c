#include "h.h"
static const int K[4] = {1, 2, 3, 4};
void f(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 3)
{
  keep_slot(&p[0]);
  peek(p, n);
  CERASTES_CHECK(p[3] == K[2]); // false: L8
}
