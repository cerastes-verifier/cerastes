#include <cerastes.h>
#include <stdlib.h>
#define RQ CERASTES_REQUIRES
#define EN CERASTES_ENSURES
#define INV CERASTES_INVARIANT
#define DEC CERASTES_DECREASES
int *probe(int *p, int n)
    RQ(cerastes_owns_block(p) && 0 <= n && n <= 10)
    EN(r, cerastes_owns_block(p) && (r == NULL || cerastes_owns_block(r)))
{
  (void)p;
  int i = 0;
  INV(0 <= i && i <= n)
  DEC(n - i)
  while (i < n) {
    if (i == 3) {
      return p;
    }
    i++;
  }
  return NULL;
}
