#include <cerastes.h>
#include <stddef.h>
int *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void where(void)
{
    static int s;
    int *g = get();
    s = 3;
    *&s = 3;
    s += 0;
    ++s;
    s--;
    CERASTES_CHECK(&s != NULL);
    CERASTES_CHECK(&s != g);
    *g = 5;
    CERASTES_CHECK(s == 3);
}
