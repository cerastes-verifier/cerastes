#include <cerastes.h>
void weird(int *u, const int *v)
CERASTES_REQUIRES(cerastes_owns(*u) && cerastes_reads(*v))
CERASTES_ENSURES(cerastes_owns(*u) && cerastes_reads(*v) && u == v);
void weird(int *u, const int *v)
{
    weird(u, v);
}
int main(void)
{
    int a = 1;
    int b = 2;
    weird(&a, &b);
    CERASTES_CHECK(a == 2);
    return 0;
}
