#include <cerastes.h>
#include <stddef.h>
struct pair { int a; int b; };
typedef int *getter_t(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
struct pair *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static struct pair s;
    return &s;
}
void use(getter_t *get) CERASTES_REQUIRES(get != NULL)
{
    int *r = get();
    struct pair *q = where();
    q->b = 3;
    *r = 5;
    CERASTES_CHECK(q->b == 3);
}
