#include <cerastes.h>
#include <stddef.h>
void keep(int *const &p);
int *get()
    CERASTES_ENSURES(r, r != NULL && cerastes::owns(*r));
void where()
{
    static int s;
    int *g = get();
    s = 3;
    *g = 5;
    CERASTES_CHECK(s == 3);
    keep(&s);
}
