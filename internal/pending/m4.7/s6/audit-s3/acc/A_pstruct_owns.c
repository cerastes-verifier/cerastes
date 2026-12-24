#include <cerastes.h>
#include <stddef.h>
struct n { int k; }; struct n g1; struct n g2;
struct n * *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
struct n * *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static struct n * s;
    return &s;
}
void use(void)
{
    struct n * *r = get();
    struct n * *q = where();
    *q = &g1;
    *r = &g2;
    CERASTES_CHECK(*q == &g1);
}
