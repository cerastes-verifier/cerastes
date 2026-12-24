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
  for (i = 0; i < n; i++) {
    switch (i) {
      case 3:
        *p = 7;
        return i;
      default:
        break;
    }
  }
  return 0;
}
