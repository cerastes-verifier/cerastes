#include <cerastes.h>
#include <stddef.h>
typedef void step_t(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && 0 <= *p && *p < 100)
    CERASTES_ENSURES(cerastes_owns(*p) && 0 <= *p && *p <= 100);
void inc(int *p)
CERASTES_REQUIRES(cerastes_owns(*p) && 0 <= *p && *p < 100)
CERASTES_ENSURES(cerastes_owns(*p) && 0 <= *p && *p <= 100)
{
    *p = *p + 1;
}
int main(void)
{
    int x = 0;
    int y = 7;
    int *q = &y;
    int i = 0;
    step_t *h = inc;
    CERASTES_INVARIANT(0 <= i && i <= 3 && 0 <= x && x <= 100)
    CERASTES_DECREASES(3 - i)
    while (i < 3)
    {
        if (h != NULL && x < 100)
        {
            h(&x);
        }
        i++;
    }
    CERASTES_CHECK(*q == 7);
    CERASTES_CHECK(x == 0);
    return 0;
}
