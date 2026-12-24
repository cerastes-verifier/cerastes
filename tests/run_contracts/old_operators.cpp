// expect: verified
// expect: native-ok
// run-contracts: ok
// Each operator with an unknown on one side or both, in a postcondition of its own, over an unchanged place.
#include <cerastes.h>

void keep(int* const p, unsigned* const u, const bool* const flag)
    CERASTES_REQUIRES(cerastes_owns(*p) && 0 < *p && *p < 100)
    CERASTES_REQUIRES(cerastes_owns(*u) && *u < 1000U && cerastes_reads(*flag))
    CERASTES_ENSURES(cerastes_owns(*p) && cerastes_owns(*u) && cerastes_reads(*flag))
    CERASTES_ENSURES(*p == cerastes_old(*p) - 0)
    CERASTES_ENSURES(*p - cerastes_old(*p) == 0)
    CERASTES_ENSURES(*p * 2 == cerastes_old(*p) * 2)
    CERASTES_ENSURES(*p / 1 == cerastes_old(*p) / 1)
    CERASTES_ENSURES(*p % 7 == cerastes_old(*p) % 7)
    CERASTES_ENSURES((*u & 6U) == (cerastes_old(*u) & 6U))
    CERASTES_ENSURES((*u | 1U) == (cerastes_old(*u) | 1U))
    CERASTES_ENSURES((*u ^ 1U) == (cerastes_old(*u) ^ 1U))
    CERASTES_ENSURES(~*u == ~cerastes_old(*u))
    CERASTES_ENSURES((*u << 1U) == (cerastes_old(*u) << 1U))
    CERASTES_ENSURES((*u >> 1U) == (cerastes_old(*u) >> 1U))
    CERASTES_ENSURES(-*p == -cerastes_old(*p))
    CERASTES_ENSURES(+*p == +cerastes_old(*p))
    CERASTES_ENSURES(!(*p != cerastes_old(*p)))
    CERASTES_ENSURES(!(cerastes_old(*p) < *p) && !(*p > cerastes_old(*p)))
    CERASTES_ENSURES(cerastes_old(*p) <= *p && *p >= cerastes_old(*p))
    CERASTES_ENSURES(cerastes_old(*p) + cerastes_old(*p) == 2 * *p)
    CERASTES_ENSURES(!cerastes_old(*flag) == !*flag)
{
    (void)p;
    (void)u;
    (void)flag;
}

int main()
{
    int p = 5;
    unsigned u = 12U;
    bool flag = false;
    keep(&p, &u, &flag);
    return 0;
}
