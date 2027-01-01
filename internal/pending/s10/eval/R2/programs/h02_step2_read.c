// H02b: step 2 with a READ through the comma's value: is the read of freed memory proved?
#include <cerastes.h>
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
  *p = 1;
  int r = *(free(p), p) + 100 / (one(), d);
  return r - 101;
}
