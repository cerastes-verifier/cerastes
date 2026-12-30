#include <cerastes.h>
#include <stdlib.h>
struct N { int *c; int v; };
void drop(struct N *p)
    CERASTES_REQUIRES(cerastes_owns_block(p) && cerastes_owns(*p->c))
    CERASTES_ENSURES(cerastes_owns_block(p) && cerastes_owns(*p->c))
{
    free(p);
}
