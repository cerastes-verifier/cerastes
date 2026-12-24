#include <cerastes.h>
#include <stddef.h>
void keep(int *p)
    CERASTES_ENSURES(true);
void get(int **o) CERASTES_REQUIRES(cerastes_owns(*o)) CERASTES_ENSURES(cerastes_owns(*o) && *o != NULL && cerastes_owns(**o));

int run(void)
    CERASTES_ENSURES(true)
{
    static int s;
    s = 3;
    keep(&s);
    s = 3;
    int *g = NULL; get(&g); *g = 5;
    CERASTES_CHECK(s == 3);
    return s;
}
