#include <cerastes.h>
#include <stddef.h>

typedef int *maker_fn(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r));

void leaky(maker_fn *m)
    CERASTES_REQUIRES(m != NULL)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    int *p = m();
    (void)p;
    i = i + 1;
  }
}
