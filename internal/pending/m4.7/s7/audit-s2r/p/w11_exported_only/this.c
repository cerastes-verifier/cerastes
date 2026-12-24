#include <cerastes.h>
#include <stddef.h>
void keep(int *p)
    CERASTES_ENSURES(true);
int *get(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void other_run(void) CERASTES_ENSURES(true) { int *g = get(); *g = 5; }
void tick(void) CERASTES_ENSURES(true);

int run(void)
    CERASTES_ENSURES(true)
{
    static int s;
    s = 3;
    keep(&s);
    s = 3;
    tick();
    CERASTES_CHECK(s == 3);
    return s;
}
