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
  int *p = q;
  int i = 0;
  INV(0 <= i && i <= n)
  DEC(n - i)
  while (i < n) {
    if (i == 3) {
      free(p);
      p = (int *)malloc(sizeof(int));
      if (p == NULL) {
        abort();
      }
      *p = 0;
      return i;
    }
    i++;
  }
  return 0;
}
