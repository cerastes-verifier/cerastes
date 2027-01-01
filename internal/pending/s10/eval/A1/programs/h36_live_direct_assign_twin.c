// H36 twin: the same with the pointers as parameters (live(q), live(e)): must be `unsequenced`
#include <cerastes.h>
#include <stdlib.h>
int ordered(int *q, int *e)
    CERASTES_REQUIRES(cerastes_live(q) && cerastes_live(e) && q <= e)
    CERASTES_ENSURES(r, cerastes_live(q) && cerastes_live(e) && 0 <= r && r <= 1)
{
  return q < e;
}
int main(void)
{
  int a[2] = {0, 0};
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return 0;
  }
  a[ordered(p, p + 1)] = (free(p), 7);
  return a[0] + a[1] - 7;
}
