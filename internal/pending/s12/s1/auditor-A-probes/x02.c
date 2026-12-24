#include <cerastes.h>
#include <stdlib.h>
#define RQ CERASTES_REQUIRES
#define EN CERASTES_ENSURES
#define INV CERASTES_INVARIANT
#define DEC CERASTES_DECREASES
int probe(int *a, int n)
    RQ(cerastes_owns_range(a, 4) && a[0] == 1 && a[3] == 5 && 0 <= n && n <= 4)
    EN(r, cerastes_owns_range(a, 4) && a[0] == 9 && a[3] == 5)
{
  int *t = a;
  a = t;
  int i = 0;
  INV(0 <= i && i <= n && cerastes_owns_range(t, 2))
  DEC(n - i)
  while (i < n) {
    t[0] = 9;
    if (i == 0) {
      return 0;
    }
    i++;
  }
  abort();
}
