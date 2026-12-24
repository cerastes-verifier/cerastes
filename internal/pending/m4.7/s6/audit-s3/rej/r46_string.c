#include <cerastes.h>
#include <stddef.h>

char * get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_string(r));
char *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static char s;
    return &s;
}
void use(void)
{
    (void)get();
    (void)where();
}
