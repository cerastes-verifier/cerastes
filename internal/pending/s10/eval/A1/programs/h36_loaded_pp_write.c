// H36: the loaded place through a pointer to a pointer: rdpp(&p) reads **pp, wr(p) writes *p
#include <cerastes.h>
int rdpp(int **pp)
    CERASTES_REQUIRES(cerastes_reads(*pp) && cerastes_reads(**pp))
    CERASTES_ENSURES(r, cerastes_reads(*pp) && cerastes_reads(**pp) && r == **pp)
{
  return **pp;
}
int wr(int *q)
    CERASTES_REQUIRES(cerastes_owns(*q))
    CERASTES_ENSURES(r, cerastes_owns(*q) && *q == 5 && r == 0)
{
  *q = 5;
  return 0;
}
int two(int a, int z)
    CERASTES_ENSURES(r, r == a)
{
  return a;
}
int main(void)
{
  int x = 1;
  int *p = &x;
  int r = two(rdpp(&p), wr(&x));
  CERASTES_CHECK(r == 1);
  return r - 1;
}
