#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct acc { int bal; int n; };
void bump(struct acc *a)
    CERASTES_REQUIRES(cerastes_owns_block(a))
    CERASTES_ENSURES(cerastes_owns_block(a));
int f(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
{
  struct acc *o = NULL;
  struct acc *q = (struct acc *)calloc(1, sizeof(struct acc));
  if (q == NULL) {
    return -1;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    bump(q);
    if (o != NULL) {
      o->bal = i;
    }
    i++;
  }
  free(q);
  return 0;
}
