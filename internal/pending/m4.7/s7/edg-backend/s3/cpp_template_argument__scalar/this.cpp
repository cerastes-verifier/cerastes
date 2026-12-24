#include <cerastes.h>
#include <stddef.h>
template <int *P>
int *taken()
{
    return P;
}
int *get()
    CERASTES_ENSURES(r, r != NULL && cerastes::owns(*r));
int *where()
{
    static int s;
    int *g = get();
    s = 3;
    *g = 5;
    CERASTES_CHECK(s == 3);
    return taken<&s>();
}
