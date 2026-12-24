#include <cerastes.h>
#include <stdlib.h>
#define RQ CERASTES_REQUIRES
#define EN CERASTES_ENSURES
#define INV CERASTES_INVARIANT
#define DEC CERASTES_DECREASES
int probe(int *q, int n)
    RQ(cerastes_owns_block(q) && 0 <= n && n <= 3)
    EN(r, cerastes_owns_block(q) && 0 <= r && r <= 3)
{
  (void)q;
  int i = 0;
  INV(0 <= i && i <= n)
  DEC(n - i)
  while (i < n) {
    int j = 0;
    INV(0 <= j && j <= n)
    DEC(n - j)
    while (j < n) {
      int k = 0;
      INV(0 <= k && k <= n)
      DEC(n - k)
      while (k < n) {
        if (i + j + k == 6) {
          return 3;
        }
        k++;
      }
      j++;
    }
    i++;
  }
  return 0;
}
