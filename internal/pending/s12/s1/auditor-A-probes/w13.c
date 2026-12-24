#include <cerastes.h>
#include <stdlib.h>
#define RQ CERASTES_REQUIRES
#define EN CERASTES_ENSURES
#define INV CERASTES_INVARIANT
#define DEC CERASTES_DECREASES
int *probe(int n)
    RQ(0 <= n && n <= 10)
    EN(r, r == NULL || cerastes_owns(*r))
{
  int x = 5;
  int *px = &x;
  int i = 0;
  INV(0 <= i && i <= n)
  DEC(n - i)
  while (i < n) {
    if (i == 3) {
      return px;
    }
    i++;
  }
  return NULL;
}
