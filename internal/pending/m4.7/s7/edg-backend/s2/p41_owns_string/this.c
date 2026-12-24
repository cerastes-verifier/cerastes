#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

char *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns_string(r));
char *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static char s;
    return &s;
}
void use(void)
{
    char *q = where();
    char *p = get();
    p[0] = 0;
    *q = 1;
    CERASTES_CHECK(p[0] == 0);
}
