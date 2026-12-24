// expect: verified
// expect: native-ok
// run-contracts: 1 ok
// run-contracts: 2 refused operands to @ L11
// An arm of `?:` beside an ordinary value of another type than `bool`.
#include <cerastes.h>

int zero(const int* const p, const bool keep)
    CERASTES_REQUIRES(cerastes_reads(*p) && *p == 0)
    CERASTES_ENSURES(cerastes_reads(*p))
    CERASTES_ENSURES(r, r == (keep ? cerastes_old(*p) : 0))
{
    (void)keep;
    (void)p;
    return 0;
}

int main()
{
    const int x = 0;
    return zero(&x, true);
}
