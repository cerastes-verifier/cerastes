#include <cerastes.h>
#include <stdlib.h>
#define RQ CERASTES_REQUIRES
#define EN CERASTES_ENSURES
#define INV CERASTES_INVARIANT
#define DEC CERASTES_DECREASES
void keep(int *x)
    RQ(cerastes_owns_block(x));
int *probe(int *q, int n)
    RQ(cerastes_owns_block(q) && 0 <= n && n <= 10)
    EN(r, cerastes_owns_block(q) && (r == NULL || cerastes_owns_block(r)))
{
  (void)q;
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return NULL;
  }
  *p = 0;
  int i = 0;
  INV(0 <= i && i <= n)
  DEC(n - i)
  while (i < n) {
    *p = i;
    if (i == 3) {
      keep(p);
      return p;
    }
    i++;
  }
  return p;
}
