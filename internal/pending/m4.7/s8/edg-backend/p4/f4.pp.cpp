#include "headpp.h"
/* the callback changes under the fold: the old value is not the new one */
static void change(struct holder *h)
    CERASTES_REQUIRES(armed(h) && get(h) == zero)
    CERASTES_ENSURES(armed(h) && get(h) == cerastes_old_value(get(h)))
{
  CERASTES_UNFOLD(armed(h));
  h->cb = one;
  CERASTES_FOLD(armed(h));
}
static void change_loop(struct holder *h, int n)
    CERASTES_REQUIRES(armed(h) && get(h) == zero)
{
  int i = 0;
  CERASTES_INVARIANT(armed(h) && get(h) == zero && 0 <= i && i <= INT_MAX)
  CERASTES_DECREASES(n > i ? n - i : 0)
  while (i < n) {
    CERASTES_UNFOLD(armed(h));
    h->cb = one;
    CERASTES_FOLD(armed(h));
    i += 1;
  }
}
static void two(struct holder *a, struct holder *b)
    CERASTES_REQUIRES(armed(a) && armed(b))
    CERASTES_ENSURES(armed(a) && armed(b) && get(a) == get(b))
{
}
static K *take(struct holder *h)
    CERASTES_REQUIRES(armed(h))
    CERASTES_ENSURES(r, armed(h) && r == get(h) && r == zero)
{
  CERASTES_UNFOLD(armed(h));
  K *c = h->cb;
  CERASTES_FOLD(armed(h));
  return c;
}
static void call_getter_value(struct holder *h)
    CERASTES_REQUIRES(armed(h))
    CERASTES_ENSURES(armed(h))
{
  CERASTES_UNFOLD(armed(h));
  int r = h->cb(3);
  CERASTES_CHECK(r >= 0);
  CERASTES_CHECK(r == 0);
  CERASTES_FOLD(armed(h));
}
