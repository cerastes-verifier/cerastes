#include <cerastes.h>
#include <stdlib.h>
struct S { int a[3]; int n; };
int main(void)
{
  int m[2][2] = {{0, 0}, {0, 0}};
  int *h = (int *)malloc(sizeof(int));
  if (h == NULL) { return 0; }
  *h = 0;
  int *q = (int *)malloc(sizeof(int));
  if (q == NULL) { free(h); return 0; }
  *q = 0;
  free(q);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(*h == 0 || cerastes_owns_block(q))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i = i + 1;
  }
  free(h);
  return 0;
}
