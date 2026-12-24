#include <string.h>
#include <cerastes.h>
#include <stddef.h>
char *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
char *where(void)
{
    static char s[4];
    char *r = strcpy(s, "a");
    return r;
}
