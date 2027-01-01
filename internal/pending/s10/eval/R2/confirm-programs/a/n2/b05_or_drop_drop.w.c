#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
int takep(const int *q, int k)
    CERASTES_ENSURES(r, r == k)
{
  return k;
}
int drop(int *p)
    CERASTES_REQUIRES(cerastes_owns_block(p) && p != NULL)
    CERASTES_ENSURES(r, r == 1)
{
  free(p);
  return 1;
}
int rd(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}
int main(void)
{
  int d = 1;
  int a = 0;
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return 0;
  }
  *p = 4;
  int *q = p;
  int r = (a != 0 || drop(p) == 1) + (a != 0 || drop(q) == 1);
  return r - 2;
}
