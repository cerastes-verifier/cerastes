#include <cerastes.h>
#include <stddef.h>
int *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
int *where(void)
    CERASTES_ENSURES(r, r != NULL)
{
    static int s[2];
    int *g = get();
    s[1] = 3;
    *g = 5;
    CERASTES_CHECK(s[1] == 3);
    return &s[1];
}
