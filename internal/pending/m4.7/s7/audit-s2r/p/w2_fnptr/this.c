#include <cerastes.h>
#include <stddef.h>
void keep(int *p)
    CERASTES_ENSURES(true);
int *get(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
typedef int *(*F)(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
int run(void)
    CERASTES_ENSURES(true)
{
    static int s;
    s = 3;
    keep(&s);
    s = 3;
    F f = get; int *g = f(); *g = 5;
    CERASTES_CHECK(s == 3);
    return s;
}
