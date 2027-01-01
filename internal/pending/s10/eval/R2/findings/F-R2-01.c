// H02: step 2 (base sets): the lifetime row of the comma's value before the free; `<` of two dead pointers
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
  int *e = p + 1;
  int r = ((free(p), p) < e) + 100 / (one(), d);
  return r - 101;
}
