// H36 twin: the same with the place written over the parameter itself (reads(*q)): must be `unsequenced`
#include <cerastes.h>
#include <stdlib.h>
int rd(int *q)
    CERASTES_REQUIRES(cerastes_reads(*q))
    CERASTES_ENSURES(r, cerastes_reads(*q) && r == *q)
{
  return *q;
}
int two(int a, int z)
    CERASTES_ENSURES(r, r == a)
{
  return a;
}
int main(void)
{
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return 0;
  }
  *p = 1;
  int r = two(rd(p), (free(p), 0));
  return r - 1;
}
