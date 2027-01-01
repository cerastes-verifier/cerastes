#include <cerastes.h>
#include <stddef.h>

typedef int *maker_fn(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r));

struct ops {
  maker_fn *mk;
};

void leaky(const struct ops *o)
    CERASTES_REQUIRES(cerastes_reads(*o) && o->mk != NULL)
    CERASTES_ENSURES(cerastes_reads(*o))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    int *p = o->mk();
    (void)p;
    i = i + 1;
  }
}
