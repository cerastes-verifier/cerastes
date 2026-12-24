#include <cerastes.h>
#include <stddef.h>
struct arr { int v[2]; };
struct arr *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
struct arr *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static struct arr s;
    return &s;
}
void use(void)
{
    struct arr *r = get();
    struct arr *q = where();
    q->v[1] = 3;
    r->v[0] = 5;
    CERASTES_CHECK(q->v[1] == 3);
}
