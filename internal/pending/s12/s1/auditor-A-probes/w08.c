#include <cerastes.h>
#include <stdlib.h>
#define RQ CERASTES_REQUIRES
#define EN CERASTES_ENSURES
#define INV CERASTES_INVARIANT
#define DEC CERASTES_DECREASES
int probe(int *p, int n)
    RQ(cerastes_owns(*p) && *p == 5 && 0 <= n && n <= 10)
    EN(r, cerastes_owns(*p) && *p == 6 && 0 <= r && r <= 10)
{
  int *t = p;
  p = t;
  int i = 0;
  INV(0 <= i && i <= n && cerastes_reads(*t))
  DEC(n - i)
  while (i < n) {
    if (*t == 5 && i == 3) {
      return i;
    }
    i++;
  }
  *p = 6;
  return 0;
}
