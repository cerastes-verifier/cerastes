#include <cerastes.h>
#include <stddef.h>

typedef int (*cb_t)(int);

static inline int inc(int x)
{
  return x > 0 ? 1 : 0;
}

cb_t pick(void)
    CERASTES_ENSURES(r, r == inc);  // <- here
