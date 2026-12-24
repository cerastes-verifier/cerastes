#include <cerastes.h>
inline void tick(void)
    CERASTES_ENSURES(1 == 1)
{
}
int count(void)
    CERASTES_ENSURES(r, r == 3 || r == 0)
{
    static int s;
    s = 3;
    tick();
    CERASTES_CHECK(s == 3);
    int v = s;
    s = 0;
    return v;
}
