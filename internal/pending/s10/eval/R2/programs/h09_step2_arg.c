// H09: step 2: a pointer argument that is a comma's value, whose left operand frees it
#include <cerastes.h>
#include <stdlib.h>
int one(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
int takep(const int *q, int k)
    CERASTES_ENSURES(r, r == k)
{
  return k;
}
int main(void)
{
  int d = 1;
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return 0;
  }
  int r = takep((free(p), p), 0) + 100 / (one(), d);
  return r - 100;
}
