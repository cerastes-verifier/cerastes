#include <cerastes.h>
#include <stdlib.h>
CERASTES_PREDICATE bool cell(int *p)
{
  return cerastes_owns_block(p);
}
int kill(int *p)
    CERASTES_REQUIRES(cell(p))
    CERASTES_ENSURES(r, r == 7)
{
  CERASTES_UNFOLD(cell(p));
  free(p);
  return 7;
}
int ordered(int *p, int *e)
    CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(e) && p <= e)
    CERASTES_ENSURES(r, cerastes_live(p) && cerastes_live(e) && 0 <= r && r <= 1)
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
  *p = 1;
  CERASTES_FOLD(cell(p));
  a[ordered(p, p)] = kill(p);
  return a[0] + a[1] - 7;
}
