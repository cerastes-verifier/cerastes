#include <cerastes.h>
#include <stdlib.h>
#define RQ CERASTES_REQUIRES
#define EN CERASTES_ENSURES
#define INV CERASTES_INVARIANT
#define DEC CERASTES_DECREASES
int probe(int n)
    RQ(0 <= n && n <= 4)
    EN(r, r == 1)
{
  int *p = (int *)malloc(4 * sizeof(int));
  if (p == NULL) {
    return 1;
  }
  p[0] = 1;
  p[1] = 1;
  p[2] = 1;
  p[3] = 5;
  int i = 0;
  INV(0 <= i && i <= n)
  DEC(n - i)
  while (i < n) {
    p[3] = 6;
    if (i == 0) {
      int v = p[3];
      free(p);
      return v == 5;
    }
    i++;
  }
  free(p);
  return 1;
}
