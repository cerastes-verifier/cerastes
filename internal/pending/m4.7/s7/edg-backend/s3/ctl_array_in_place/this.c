#include <cerastes.h>
#include <stddef.h>
int *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void where(void)
{
    static int s[2];
    int *g = get();
    s[0] = 3;
    *s = 3;
    *(s + 1) = 4;
    1[s] = 4;
    CERASTES_CHECK(s != g && &s[1] != g);
    *g = 5;
    CERASTES_CHECK(s[0] == 3 && sizeof s == 2 * sizeof(int));
}
