#include <cerastes.h>
#include <stddef.h>
struct pair { int a; int b; };
int *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
struct pair *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static struct pair s;
    int *g = get();
    s.b = 3;
    *g = 5;
    CERASTES_CHECK(s.b == 3);
    return &s;
}
