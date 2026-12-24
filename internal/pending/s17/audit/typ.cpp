#include <cerastes.h>
int g(const int* const p)
    CERASTES_REQUIRES(cerastes_reads(*p) && *p == 0)
    CERASTES_ENSURES(cerastes_reads(*p))
    CERASTES_ENSURES(sizeof(__typeof__(cerastes_old(*p))) == 4)
{
    return *p;
}
int main()
{
    const int x = 0;
    return g(&x);
}
