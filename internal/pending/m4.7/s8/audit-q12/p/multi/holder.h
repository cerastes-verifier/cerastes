// A program's header: a holder of a callback, its default callback and the predicate that names it.
#ifndef HOLDER_H
#define HOLDER_H
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
struct holder { int (*cb)(int); };
static inline int inc(int x) { return x < INT_MAX ? x + 1 : x; }
CERASTES_PREDICATE static bool armed(struct holder *h)
{
  return cerastes_owns_block(h) && h->cb == inc;
}
struct holder *create(void)
    CERASTES_ENSURES(r, armed(r));
#endif
