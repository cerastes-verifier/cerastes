#include <cerastes.h>
#include <stddef.h>
struct pair { int a; int b; };
int *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
struct pair *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static struct pair s;
    return &s;
}
int *cnt(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static int n;
    return &n;
}
void use(void)
{
    int *r = get();
    struct pair *q = where();
    int *c = cnt();
    q->b = 3;
    *c = 4;
    *r = 5;
    CERASTES_CHECK(q->b == 3 || *c == 4);
    CERASTES_CHECK(*c == 4);
}
