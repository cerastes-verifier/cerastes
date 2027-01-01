#include <cerastes.h>
#include <stddef.h>
typedef void cb_t(void);
static int *cell(void)
CERASTES_ENSURES(r, cerastes_owns(*r))
{
    static int s;
    return &s;
}
static void bump(void)
{
    int *c = cell();
    *c = 7;
}
int main(void)
{
    cb_t *h = bump;
    int *p = cell();
    *p = 1;
    int i = 0;
    CERASTES_INVARIANT(0 <= i && i <= 2)
    CERASTES_DECREASES(2 - i)
    while (i < 2)
    {
        if (h != NULL)
        {
            h();
        }
        i++;
    }
    CERASTES_CHECK(*p == 1);
    return 0;
}
