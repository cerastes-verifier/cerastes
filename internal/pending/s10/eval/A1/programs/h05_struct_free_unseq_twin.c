// H05 twin: the scalar form: must be `unsequenced`
#include <cerastes.h>
#include <stdlib.h>
int two(int *q, int z)
    CERASTES_REQUIRES(z == 0)
    CERASTES_ENSURES(r, r == 0)
{
  return z;
}
int main(void)
{
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return 0;
  }
  int r = two(p, (free(p), 0));
  return r;
}
