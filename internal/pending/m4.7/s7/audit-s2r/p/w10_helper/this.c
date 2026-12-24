#include <cerastes.h>
#include <stddef.h>
void keep(int *p)
    CERASTES_ENSURES(true);
int *get(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
static int *via(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r)) { return get(); }

int run(void)
    CERASTES_ENSURES(true)
{
    static int s;
    s = 3;
    keep(&s);
    s = 3;
    int *g = via(); *g = 5;
    CERASTES_CHECK(s == 3);
    return s;
}
