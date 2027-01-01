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
int get(int *p)
    CERASTES_REQUIRES(cell(p))
    CERASTES_ENSURES(r, cell(p) && 0 <= r && r <= 1)
{
  CERASTES_UNFOLD(cell(p));
  int r = *p != 0;
  CERASTES_FOLD(cell(p));
  return r;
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
  a[get(p)] = kill(p);
  return a[0] + a[1] - 7;
}
