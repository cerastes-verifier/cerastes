#include "head.h"
static void loop(struct holder *h, int n)
    CERASTES_REQUIRES(armed(h) && get(h) == zero)
    CERASTES_ENSURES(armed(h) && get(h) == cerastes_old_value(get(h)) && get(h) == zero)
{
  int i = 0;
  CERASTES_INVARIANT(armed(h) && get(h) == cerastes_old_value(get(h)) && get(h) == zero && 0 <= i && i <= INT_MAX)
  CERASTES_DECREASES(n > i ? n - i : 0)
  while (i < n) {
    i += 1;
  }
}
static void loop2(struct holder *h, int n)
    CERASTES_REQUIRES(armed(h) && get(h) == zero)
    CERASTES_ENSURES(armed(h))
{
  int i = 0;
  CERASTES_INVARIANT(armed(h) && get(h) == cerastes_old_value(get(h)) && 0 <= i && i <= INT_MAX)
  CERASTES_DECREASES(n > i ? n - i : 0)
  while (i < n) {
    CERASTES_UNFOLD(armed(h));
    h->cb = one;
    CERASTES_FOLD(armed(h));
    i += 1;
  }
}
