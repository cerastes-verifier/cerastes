#include <cerastes.h>
#include <stdlib.h>

struct S {
  int a[3];
  int n;
};

int main(void)
{
  int flag = 1;
  int *pf = &flag;
  int m[2][2] = {{1, 1}, {1, 1}};
  struct S s = {{1, 1, 1}, 1};
  int *h = (int *)malloc(sizeof(int));
  if (h == NULL) {
    return 0;
  }
  *h = 1;
  int *q = (int *)malloc(sizeof(int));
  if (q == NULL) {
    free(h);
    return 0;
  }
  *q = 0;
  free(q);
  int i = 0;
  int k = 0;
  CERASTES_INVARIANT(0 <= k && k <= 1)
  CERASTES_DECREASES(1 - k)
  while (k < 1) {
  i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(s.a[i] == 0 && i < 3 || cerastes_owns_block(q))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i = i + 1;
  }
  k = k + 1;
  }
  free(h);
  return (*pf) * 0 + m[0][0] * 0 + s.n * 0 + k * 0;
}
