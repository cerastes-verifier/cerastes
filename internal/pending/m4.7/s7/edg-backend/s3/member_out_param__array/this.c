#include <cerastes.h>
#include <stddef.h>
int *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void where(int **out)
    CERASTES_REQUIRES(cerastes_owns(*out))
    CERASTES_ENSURES(cerastes_owns(*out))
{
    static int s[2];
    int *g = get();
    s[1] = 3;
    *g = 5;
    CERASTES_CHECK(s[1] == 3);
    *out = &s[1];
}
