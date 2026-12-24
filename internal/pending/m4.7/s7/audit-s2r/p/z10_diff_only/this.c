#include <cerastes.h>
#include <stddef.h>

void keep(int *p)
    CERASTES_ENSURES(true);
int *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
int run(void)
    CERASTES_ENSURES(true)
{
    static int b2[2];
    b2[1] = 3;
    int *p = b2; long d = (p + 1) - b2; if (d == 1) { keep(NULL); }
    b2[1] = 3;
    int *g = get();
    *g = 5;
    CERASTES_CHECK(b2[1] == 3);
    return b2[1] == 3 ? 0 : 1;
}
