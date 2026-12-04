#include <cerastes.h>
#include <stdlib.h>
struct N { int v; };
int g(struct N *b, int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_block(b) && cerastes_owns_range(p + 1, n) && 1 <= n)
    CERASTES_ENSURES(r, cerastes_owns_block(b) && cerastes_owns_range(p + 1, n));
int caller(struct N *b, int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_block(b) && cerastes_owns_range(p, n) && 3 <= n)
    CERASTES_ENSURES(r, cerastes_owns_block(b) && cerastes_owns_range(p, n))
{ return g(b, p, 2); }
