#include <cerastes.h>
const int *view(void)
CERASTES_ENSURES(r, cerastes_reads(*r))
{
    static int s;
    return &s;
}
void poke(void)
{
    const int *w = view();
    int *m = (int *)w;
    *m = 9;
}
int main(void)
{
    const int *p = view();
    int before = *p;
    poke();
    CERASTES_CHECK(*p == before);
    return 0;
}
