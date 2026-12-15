#include <cerastes.h>
CERASTES_LEMMA(void lem(int v) CERASTES_REQUIRES(v >= 0) CERASTES_ENSURES(v >= 0) { })
int f(void)
{
    int a[2] = {1, 2};
    CERASTES_GHOST(lem(a[0]));
    return a[1];
}
