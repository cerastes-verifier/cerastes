// H36: live(*pp), the liveness share of a pointer loaded through a pointer to a pointer, beside free(p)
#include <cerastes.h>
#include <stdlib.h>
int use_pp(int **pp)
    CERASTES_REQUIRES(cerastes_reads(*pp) && cerastes_live(*pp))
    CERASTES_ENSURES(r, cerastes_reads(*pp) && cerastes_live(*pp) && r == 1)
{
  return *pp != NULL;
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
  int r = two(use_pp(&p), (free(p), 0));
  return r - 1;
}
