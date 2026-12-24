#include <cerastes.h>
#include <stddef.h>
char *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void where(void)
{
    static char s[4];
    char *g = get();
    s[0] = 3;
    *g = 5;
    CERASTES_CHECK(s[0] == 3);
}
