#include <cerastes.h>
#include <stddef.h>
void keep(int *p)
    CERASTES_ENSURES(true);
int *get(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

int run(void)
    CERASTES_ENSURES(true)
{
    static int s;
    s = 3;
    keep(&s);
    s = 3;
    int k = 0; while (k < 2) CERASTES_INVARIANT(0 <= k && k <= 2 && get() != NULL) CERASTES_DECREASES(2 - k) { k = k + 1; }
    CERASTES_CHECK(s == 3);
    return s;
}
