#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct holder {
  int (*cb)(int);
};

static inline int inc(int x)
{
  return x > 0 ? 1 : 0;
}

CERASTES_PREDICATE static bool armed(struct holder *h)
{
  return cerastes_owns_block(h) && h->cb == inc;
}

struct holder *holder_new(void)
    CERASTES_ENSURES(r, armed(r));
