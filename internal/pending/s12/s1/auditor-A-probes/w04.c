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
  int freed = 0;
  int i = 0;
  INV(0 <= i && i <= n && (freed == 0 || freed == 1) && (freed == 1 || cerastes_owns_block(q)))
  DEC(n - i)
  while (i < n) {
    if (i == 2) {
      if (freed == 0) {
        free(q);
        freed = 1;
      }
    }
    if (i == 5) {
      return i;
    }
    i++;
  }
  if (freed == 1) {
    abort();
  }
  return 0;
}
