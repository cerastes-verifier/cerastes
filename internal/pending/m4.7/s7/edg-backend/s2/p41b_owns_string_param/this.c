#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

void get(char *p)
    CERASTES_REQUIRES(cerastes_owns_string(p))
    CERASTES_ENSURES(cerastes_owns_string(p));
char *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static char s;
    return &s;
}
void use(char *p)
    CERASTES_REQUIRES(cerastes_owns_string(p))
    CERASTES_ENSURES(cerastes_owns_string(p))
{
    char *q = where();
    get(p);
    *q = 1;
    CERASTES_CHECK(cerastes_strlen(p) >= 0);
}
