#include <cerastes.h>
#include <stddef.h>

typedef int *maker_fn(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r));

void leaky(maker_fn *m)
    CERASTES_REQUIRES(m != NULL)
{
  int *p = m();
  (void)p;
}
