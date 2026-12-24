#include <cerastes.h>
#include <stdlib.h>
#define RQ CERASTES_REQUIRES
#define EN CERASTES_ENSURES
#define INV CERASTES_INVARIANT
#define DEC CERASTES_DECREASES
int probe(int *p, int n)
    RQ(cerastes_owns(*p) && *p == 5 && 0 <= n && n <= 10)
    EN(r, cerastes_owns(*p) && *p == 5 && 0 <= r && r <= 10)
{
  int i = 0;
  INV(0 <= i && i <= n && *p == 5)
  DEC(n - i)
  while (i < n) {
    *p = 7;
    if (i == 3) {
      return i;
    }
    *p = 5;
    i++;
  }
  return 0;
}
