#include <cerastes.h>
#include <stdlib.h>
struct N { int v; };
int g(struct N *b, int *p, int i)
    CERASTES_REQUIRES(cerastes_owns_block(b) && cerastes_owns(p[i]) && 0 <= i)
    CERASTES_ENSURES(r, cerastes_owns_block(b) && cerastes_owns(p[i]))
{ p[i] = 0; b->v = 1; return 0; }
