#include "head.h"
/* f's contract applies the very getter that names f */
static int reent(int x) CERASTES_ENSURES(r, r >= 0);
CERASTES_PURE int is_reent(struct holder *h)
    CERASTES_REQUIRES(armed(h))
{
  return cerastes_unfolding(armed(h), h->cb == reent ? 1 : 0);
}
static int reent(int x)
    CERASTES_ENSURES(r, r >= 0)
{
  (void)x;
  return 3;
}
static void u(struct holder *h)
    CERASTES_REQUIRES(armed(h) && is_reent(h) == 1)
    CERASTES_ENSURES(armed(h))
{
}
