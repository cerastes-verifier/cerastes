#include <cerastes.h>
#include <stddef.h>
struct with;
typedef int H(struct with *w);
struct with { H *cb; };
CERASTES_PREDICATE bool armed3(struct with *w) { return cerastes_owns_block(w) && w->cb != NULL; }
static int f(struct with *w);
CERASTES_PURE int names3(struct with *w)
    CERASTES_REQUIRES(armed3(w))
{
  return cerastes_unfolding(armed3(w), w->cb == f ? 1 : 0);
}
static int f(struct with *w)
    CERASTES_REQUIRES(armed3(w))
    CERASTES_DECREASES(names3(w))
    CERASTES_ENSURES(armed3(w))
{
  return 1;
}
