#include <cerastes.h>
#include <stddef.h>
struct one { int k; };
int *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
struct one *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static struct one s;
    return &s;
}
void use(void)
{
    int *r = get();
    struct one *q = where();
    q->k = 3;
    *r = 5;
    CERASTES_CHECK(q->k == 3);
}
