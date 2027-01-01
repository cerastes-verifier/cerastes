// H36 twin: live(q) over the parameter itself beside free(p): must be `unsequenced` (record 0028 item 13, audit round 4)
#include <cerastes.h>
#include <stdlib.h>
int use_live(int *q)
    CERASTES_REQUIRES(cerastes_live(q))
    CERASTES_ENSURES(r, cerastes_live(q) && r == 1)
{
  return q != NULL;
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
  int r = two(use_live(p), (free(p), 0));
  return r - 1;
}
