#include <string.h>
#include <cerastes.h>
#include <stddef.h>
char *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
char *where(void)
{
    static char s[4];
    char *g = get();
    s[0] = 3;
    *g = 5;
    CERASTES_CHECK(s[0] == 3);
    s[0] = 'a';
    s[1] = 0;
    return (strchr)(s, 'a');
}
