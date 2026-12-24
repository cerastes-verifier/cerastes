#include <cerastes.h>
#include <stddef.h>
extern "C" void keep(int *p)
    CERASTES_ENSURES(true);
extern "C" int *get() CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
static void use(int *g = get()) CERASTES_REQUIRES(cerastes_owns(*g)) CERASTES_ENSURES(true) { *g = 5; }

extern "C" int run()
    CERASTES_ENSURES(true)
{
    static int s;
    s = 3;
    keep(&s);
    s = 3;
    use();
    CERASTES_CHECK(s == 3);
    return s;
}
