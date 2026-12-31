#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

struct st { const int t[2]; int a[2]; int m[2][2]; int k; };
struct in { struct st s; int z; };
CERASTES_PURE bool nn(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE bool nz(int i, int n) { return !(0 <= i && i < n) || i >= 0; }

int main(void)
{
  int w[3] = {1, 2, 3};
  int c = 0;
  struct st *p = (struct st *)calloc(1, sizeof(struct st));
  if (p == NULL) { return 0; }
  free(p);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && c == 0)
  CERASTES_INVARIANT(c > 0 || cerastes_forall(nn, (const int *)p->t, 0))
  CERASTES_DECREASES(3 - i)
  while (i < 3) { i++; }
  return w[0] * 0;
}
