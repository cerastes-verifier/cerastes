#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct acc { int bal; int n; };
void bump(struct acc *a)
    CERASTES_REQUIRES(cerastes_owns_block(a))
    CERASTES_ENSURES(cerastes_owns_block(a));
void f(struct acc *a, struct acc *b, int n)
    CERASTES_REQUIRES((a == NULL || cerastes_owns_block(a)) && cerastes_owns_block(b) && 0 <= n && n <= 100)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    bump(b);
    if (a != NULL) {
      a->bal = i;
    }
    i++;
  }
  free(b);
  free(a);
}
