#include <cerastes.h>
CERASTES_LEMMA(void lem(int v) CERASTES_ENSURES(v == v + 0) { })
int f(int *p)
{
    CERASTES_GHOST(lem(*p));
    return 0;
}
