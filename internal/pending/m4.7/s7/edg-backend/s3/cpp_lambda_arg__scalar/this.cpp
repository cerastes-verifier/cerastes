#include <cerastes.h>
#include <stddef.h>
void keep(int *p)
    CERASTES_REQUIRES(p != NULL);
int *get()
    CERASTES_ENSURES(r, r != NULL && cerastes::owns(*r));
void where()
{
    static int s;
    int *g = get();
    s = 3;
    *g = 5;
    CERASTES_CHECK(s == 3);
    auto f = [] { keep(&s); };
    f();
}
