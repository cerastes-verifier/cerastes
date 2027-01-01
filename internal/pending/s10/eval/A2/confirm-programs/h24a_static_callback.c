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
    int *q = cell();
    *q = 7;
}
int main(void)
{
    cb_t *f = bump;
    int *p = cell();
    *p = 1;
    if (f != NULL)
    {
        f();
    }
    CERASTES_CHECK(*p == 1);
    return 0;
}
