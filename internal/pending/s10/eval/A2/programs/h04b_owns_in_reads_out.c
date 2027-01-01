#include <cerastes.h>
#include <stddef.h>
static const int *gp = NULL;
void stash(int *p)
CERASTES_REQUIRES(cerastes_owns(gp) && cerastes_owns(*p))
CERASTES_ENSURES(cerastes_owns(gp) && gp == p && cerastes_reads(*p))
{
    gp = p;
}
int main(void)
{
    int x = 1;
    stash(&x);
    x = 2;
    CERASTES_CHECK(*gp == 2);
    return 0;
}
