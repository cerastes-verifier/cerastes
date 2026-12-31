#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct triple { int m0; int m1; int m2; };
static const struct triple A = {1, 2, 3};
void watch(const struct triple *p)
    CERASTES_REQUIRES(cerastes_live(p));
int watchA(const struct triple *p)
    CERASTES_REQUIRES(cerastes_live(p))
    CERASTES_ENSURES(r, r == 2)
{
  return A.m1;
}
int holder(const struct triple *p)
    CERASTES_REQUIRES(cerastes_reads(p->m1))
    CERASTES_ENSURES(r, cerastes_reads(p->m1))
{
  int v = A.m0;
  int u = watchA(p);
  (void)u;
  return v;
}
