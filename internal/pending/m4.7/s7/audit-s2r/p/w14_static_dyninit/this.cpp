#include <cerastes.h>
#include <stddef.h>
extern "C" void keep(int *p)
    CERASTES_ENSURES(true);
extern "C" int *get() CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

extern "C" int run()
    CERASTES_ENSURES(true)
{
    static int s;
    s = 3;
    keep(&s);
    s = 3;
    static int *g = get(); *g = 5;
    CERASTES_CHECK(s == 3);
    return s;
}
