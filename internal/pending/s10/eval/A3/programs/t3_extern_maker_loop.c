#include <cerastes.h>
#include <stddef.h>

int *make(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r));

void leaky(void)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    int *p = make();
    (void)p;
    i = i + 1;
  }
}
