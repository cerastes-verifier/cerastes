#include <cerastes.h>
#include <stdlib.h>
#define RQ CERASTES_REQUIRES
#define EN CERASTES_ENSURES
#define INV CERASTES_INVARIANT
#define DEC CERASTES_DECREASES
int probe(int *q, int *z, int n, int c)
    RQ(cerastes_owns_block(q) && cerastes_owns_block(z) && 0 <= n && n <= 10)
    EN(r, cerastes_owns_block(q) && cerastes_owns_block(z) && 0 <= r && r <= 10)
{
  (void)q;
  int i = 0;
  if (c != 0) {
    free(z);
  }
  INV(0 <= i && i <= n)
  DEC(n - i)
  while (i < n) {
    if (i == 2) {
      return 2;
    }
    i++;
  }
  if (c != 0) {
    abort();
  }
  return 0;
}
