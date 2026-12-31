#include <cerastes.h>
#include <stddef.h>
struct triple { int m0; int m1; int m2; };
static const struct triple A = {1, 2, 3};
void watch(const struct triple *p)
    CERASTES_REQUIRES(cerastes_live(p));
int holder(const struct triple *p)
    CERASTES_REQUIRES(cerastes_reads(p->m1))
    CERASTES_ENSURES(r, cerastes_reads(p->m1))
{
  const struct triple *k = &A;
  int v = A.m0;
  if (p == k) { watch(p); }
  return v;
}
