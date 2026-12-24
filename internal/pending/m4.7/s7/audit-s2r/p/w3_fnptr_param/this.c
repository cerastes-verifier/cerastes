#include <cerastes.h>
#include <stddef.h>
void keep(int *p)
    CERASTES_ENSURES(true);
int *get(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
typedef int *G(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
static void use(G *f) CERASTES_REQUIRES(f != NULL) CERASTES_ENSURES(true) { int *g = f(); *g = 5; }

int run(void)
    CERASTES_ENSURES(true)
{
    static int s;
    s = 3;
    keep(&s);
    s = 3;
    use(get);
    CERASTES_CHECK(s == 3);
    return s;
}
