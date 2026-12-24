#include <cerastes.h>
#include <stddef.h>

void keep(char *p)
    CERASTES_ENSURES(true);
char *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns_string(r));
int run(void)
    CERASTES_ENSURES(true)
{
    static char buf[4];
    buf[0] = 'a'; buf[1] = 0;
    keep(buf);
    buf[0] = 'a'; buf[1] = 0;
    char *g = get();
    if (g[0] != 0) { g[0] = 'x'; }
    CERASTES_CHECK(buf[0] == 'a');
    return buf[0] == 'a' ? 0 : 1;
}
