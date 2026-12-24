#include <cerastes.h>
#include <stddef.h>

void keep(char *p)
    CERASTES_ENSURES(true);
char *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
int run(void)
    CERASTES_ENSURES(true)
{
    static const char buf[2] = "a";
    
    keep(buf);
    
    char *g = get();
    *g = 'x';
    CERASTES_CHECK(buf[0] == 'a');
    return buf[0] == 'a' ? 0 : 1;
}
