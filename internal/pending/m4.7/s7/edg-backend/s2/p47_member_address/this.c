#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct two
{
    int a;
    int b;
};
struct two *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns_block(&r->b));
int *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static int s;
    return &s;
}

void use(void)
{
    int *q = where();
    struct two *p = get();
}
