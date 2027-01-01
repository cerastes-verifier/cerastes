#include <cerastes.h>
#include <stdlib.h>
int ordered(int *p, int *e, int n)
    CERASTES_REQUIRES(n >= 0 && cerastes_reads_range(p, n) && cerastes_reads_range(e, n) && p <= e)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && cerastes_reads_range(e, n) && 0 <= r && r <= 1)
{
  return p < e;
}
int main(void)
{
  int a[2] = {0, 0};
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return 0;
  }
  a[ordered(p, p + 1, 0)] = (free(p), 7);
  return a[0] + a[1] - 7;
}
