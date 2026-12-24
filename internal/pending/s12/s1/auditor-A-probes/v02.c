#include <cerastes.h>
#include <stdlib.h>
#define RQ CERASTES_REQUIRES
#define EN CERASTES_ENSURES
#define INV CERASTES_INVARIANT
#define DEC CERASTES_DECREASES
void give(int *x)
    EN(cerastes_owns_block(x));
int probe(int *q, int n)
    RQ(cerastes_owns_block(q) && 0 <= n && n <= 10)
    EN(r, cerastes_owns_block(q) && 0 <= r && r <= 2)
{
  int *a = q;
  int i = 0;
  INV(0 <= i && i <= n)
  DEC(n - i)
  while (i < n) {
    if (i == 3) {
      return 3;
    }
    i++;
  }
  (void)a;
  return 0;
}
