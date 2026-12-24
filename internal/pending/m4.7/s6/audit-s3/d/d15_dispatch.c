#include <cerastes.h>
#include <stddef.h>
struct pair { int a; int b; };
typedef int *getter_t(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
int *impl(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static int n;
    return &n;
}
struct pair *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static struct pair s;
    return &s;
}
int use(getter_t *g) CERASTES_REQUIRES(g != NULL)
{
    struct pair *q = where();
    int *r = g();
    q->b = 3;
    *r = 5;
    CERASTES_CHECK(q->b == 3);
    return 0;
}
int top(void)
{
    return use(impl);
}
