#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
int one(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
int main(void)
{
  int d = 1;
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return 0;
  }
  int *e = p + 1;
  int r = ((free(p), p) < e) + 100 / (one(), d);
  CERASTES_CHECK(r == 102);
  return r - 101;
}
