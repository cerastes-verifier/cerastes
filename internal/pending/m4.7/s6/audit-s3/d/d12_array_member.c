#include <cerastes.h>
#include <stddef.h>
struct arr { int v[2]; };
int *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
int *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static struct arr s;
    return &s.v[0];
}
void use(void)
{
    int *r = get();
    int *q = where();
    *q = 3;
    *r = 5;
    CERASTES_CHECK(*q == 3);
}
