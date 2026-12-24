#include <string.h>
#include <cerastes.h>
#include <stddef.h>
char *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
char *where(void)
{
    static char s;
    char *g = get();
    s = 3;
    *g = 5;
    CERASTES_CHECK(s == 3);
    char *r = memset(&s, 0, 1);
    return r;
}
