#include <cerastes.h>
CERASTES_LEMMA(void lem(int v) CERASTES_REQUIRES(v >= 0) CERASTES_ENSURES(v >= 0) { })
int f(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && *p >= 0)
    CERASTES_ENSURES(cerastes_owns(*p))
{
    CERASTES_GHOST(lem(*p));
    return 0;
}
