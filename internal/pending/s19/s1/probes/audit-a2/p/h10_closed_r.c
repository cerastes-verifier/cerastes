#include <cerastes.h>
#include <stddef.h>
struct triple { int m0; int m1; int m2; };
static const struct triple A = {1, 2, 3};
static void watch(const struct triple *p)
    CERASTES_REQUIRES(cerastes_live(p))
{
  (void)p;
}
int holder(const struct triple *p)
    CERASTES_REQUIRES(cerastes_reads(p->m1))
    CERASTES_ENSURES(r, r == 1)
{
  int v = A.m0;
  watch(p);
  return v;
}
static struct triple G;
int main(void)
{
  G.m0 = 1; G.m1 = 2; G.m2 = 3;
  int r = holder(&G);
  G.m0 = 9;
  CERASTES_CHECK(G.m1 == 2);
  return r - 1;
}
