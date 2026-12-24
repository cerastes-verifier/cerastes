#include <cerastes.h>
#include <stddef.h>
int *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void where(void)
{
    static int s[2];
    int *g = get();
    for (int *p = s; p != s + 2; ++p)
        CERASTES_INVARIANT(s <= p && p <= s + 2)
    {
        *p = 3;
    }
    *g = 5;
    CERASTES_CHECK(s[0] == 3);
}
