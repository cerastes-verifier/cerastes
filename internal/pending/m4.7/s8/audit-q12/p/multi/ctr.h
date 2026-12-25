#ifndef CTR_H
#define CTR_H
#include <cerastes.h>
struct holder { int (*cb)(int); };
static inline int inc(int x) { return x > 0 ? 1 : 0; }
void set(struct holder *h)
    CERASTES_REQUIRES(cerastes_owns(h->cb))
    CERASTES_ENSURES(cerastes_owns(h->cb) && h->cb == inc);
#endif
