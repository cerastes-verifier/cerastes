#include "head.h"
/* f's own contract applies the getter that names f, by way of a parameter of the predicate type */
struct with { K *cb; };
CERASTES_PREDICATE bool armed3(struct with *w) { return cerastes_owns_block(w) && w->cb != NULL; }
static int uses(struct with *w);
CERASTES_PURE int names3(struct with *w)
    CERASTES_REQUIRES(armed3(w))
{
  return cerastes_unfolding(armed3(w), w->cb == NULL ? 1 : 0);
}
CERASTES_PURE int q(struct holder *h) CERASTES_REQUIRES(armed(h)) { return cerastes_unfolding(armed(h), h->cb == other_fn ? 1 : 0); }
