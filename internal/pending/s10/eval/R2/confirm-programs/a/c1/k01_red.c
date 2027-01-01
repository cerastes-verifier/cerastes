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
  int r = ((free(p), p) == NULL) + 100 / (one(), d);
  return 0 * r;
}
