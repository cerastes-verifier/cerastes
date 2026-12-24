#include <cerastes.h>
#include <stddef.h>
int *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void where(void)
{
    static int s[4];
    int *g = get();
    s[0] = 3;
    CERASTES_CHECK(&s[3] - &s[0] == 3);
    CERASTES_CHECK(&s[1] > &s[0]);
    *g = 5;
    CERASTES_CHECK(s[0] == 3);
}
