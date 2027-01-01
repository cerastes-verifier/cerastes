#include <cerastes.h>
#include <stdlib.h>
int use(int **pp)
    CERASTES_REQUIRES(cerastes_reads(*pp) && cerastes_live(*pp))
    CERASTES_ENSURES(r, cerastes_reads(*pp) && cerastes_live(*pp) && r == 0)
{
  return *pp == NULL;
}
int main(void)
{
  int *p = (int *)malloc(sizeof(int));
  return p == NULL ? 0 : use(&p) + (free(p), 0);
}
