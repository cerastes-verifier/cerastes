#include <cerastes.h>
#include <stddef.h>
static int *gp = NULL;
void keep(int *p)
CERASTES_REQUIRES(cerastes_owns(gp) && cerastes_reads(*p))
CERASTES_ENSURES(cerastes_owns(gp) && gp == p && cerastes_reads(*gp))
{
    gp = p;
}
int use(void)
CERASTES_REQUIRES(cerastes_reads(gp) && cerastes_reads(*gp))
CERASTES_ENSURES(cerastes_reads(gp) && cerastes_reads(*gp))
{
    return *gp;
}
void mid(void)
CERASTES_REQUIRES(cerastes_owns(gp))
CERASTES_ENSURES(cerastes_owns(gp) && cerastes_reads(*gp))
{
    int x = 1;
    keep(&x);
}
int main(void)
{
    mid();
    return use() - 1;
}
