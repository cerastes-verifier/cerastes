#include <cerastes.h>
struct pair
{
    int a;
    int b;
};
int both(struct pair *s, const int *pa)
CERASTES_REQUIRES(cerastes_owns(*s) && cerastes_reads(*pa))
CERASTES_ENSURES(r, cerastes_owns(*s) && cerastes_reads(*pa) && *pa == cerastes_old(*pa))
{
    s->b = 5;
    return *pa;
}
int main(void)
{
    struct pair st = {1, 2};
    int v = both(&st, &st.b);
    CERASTES_CHECK(st.b == 2);
    CERASTES_CHECK(0 == 1);
    return 0;
}
