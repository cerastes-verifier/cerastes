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
  return cerastes_owns_block(h);
}

CERASTES_PURE static bool is_inc(struct holder *h)
    CERASTES_REQUIRES(armed(h))
{
  return cerastes_unfolding(armed(h), h->cb == inc);  // <- here
}

inline struct holder *create(void)
    CERASTES_ENSURES(r, armed(r) && is_inc(r))
{
  struct holder *h = (struct holder *)malloc(sizeof(struct holder));
  if (h == NULL) {
    abort();
  }
  h->cb = inc;
  CERASTES_FOLD(armed(h));
  return h;
}
