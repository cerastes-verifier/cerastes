#include <cerastes.h>
#include <stddef.h>
int *get()
    CERASTES_ENSURES(r, r != NULL && cerastes::owns(*r));
int *where()
{
    static int s;
    int *g = get();
    s = 3;
    *g = 5;
    CERASTES_CHECK(s == 3);
    auto f = [&r = s] { return &r; };
    return f();
}
