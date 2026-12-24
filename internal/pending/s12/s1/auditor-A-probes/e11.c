#include <cerastes.h>
#include <stdlib.h>
#define RQ CERASTES_REQUIRES
#define EN CERASTES_ENSURES
#define INV CERASTES_INVARIANT
#define DEC CERASTES_DECREASES
int probe(int *q, int n)
    RQ(cerastes_owns_block(q) && 0 <= n && n <= 10)
    EN(r, cerastes_owns_block(q) && 0 <= r && r <= 10)
{
  (void)q;
  int i = 0;
  INV(0 <= i && i <= n)
  DEC(n - i)
  do {
    int x = i;
    int *px = &x;
    if (*px == 3) {
      free(q);
      return i;
    }
    i++;
  } while (i < n);
  return 0;
}
