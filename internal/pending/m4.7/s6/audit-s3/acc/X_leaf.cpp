#include <cerastes.h>
#include <stddef.h>
struct pair { int a; int b; };
extern "C" {

int *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
struct pair *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static struct pair s;
    return &s;
}
void use(void)
{
    int *r = get();
    struct pair *q = where();
    q->b = 3;
    *r = 5;
    CERASTES_CHECK(q->b == 3);
}
}
