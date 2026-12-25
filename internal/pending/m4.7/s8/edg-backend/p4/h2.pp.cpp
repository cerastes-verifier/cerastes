#include "headpp.h"
struct other { K *cb; int k; };
CERASTES_PREDICATE bool armed2(struct other *h) { return cerastes_owns_block(h) && h->cb != nullptr; }
CERASTES_PURE int names(struct other *h);
static int self(int x);
CERASTES_PURE int names(struct other *h)
    CERASTES_REQUIRES(armed2(h))
{
  return cerastes_unfolding(armed2(h), h->cb == self ? 1 : 0);
}
static int self(int x)
    CERASTES_ENSURES(r, r >= 0)
{
  return x;
}
struct with { K *cb; };
CERASTES_PREDICATE bool armed3(struct with *w) { return cerastes_owns_block(w) && w->cb != nullptr; }
CERASTES_PURE K *get3(struct with *w) CERASTES_REQUIRES(armed3(w)) { return cerastes_unfolding(armed3(w), w->cb); }
static int uses(int x);
CERASTES_PURE int names3(struct with *w)
    CERASTES_REQUIRES(armed3(w))
{
  return cerastes_unfolding(armed3(w), w->cb == uses ? 1 : 0);
}
static int uses(int x)
    CERASTES_ENSURES(r, r >= 0)
{
  return 1;
}
static void v(struct with *w, int *out)
    CERASTES_REQUIRES(armed3(w) && get3(w) == uses && names3(w) == 1)
    CERASTES_ENSURES(armed3(w))
{
}
