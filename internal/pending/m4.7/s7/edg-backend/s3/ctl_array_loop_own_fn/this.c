#include <cerastes.h>
#include <stddef.h>
int *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void where(void)
{
    static int s[2];
    int *g = get();
    int i = 0;
    CERASTES_DECREASES(2 - i)
    CERASTES_INVARIANT(0 <= i && i <= 2)
    while (i < 2)
    {
        s[i] = 3;
        ++i;
    }
    s[1] = 3;
    *g = 5;
    CERASTES_CHECK(s[1] == 3);
}
