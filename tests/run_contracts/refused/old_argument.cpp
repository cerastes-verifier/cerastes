// expect: verified
// expect: native-ok
// run-contracts: 1 ok
// run-contracts: 2 refused cannot convert @ L15
// An unknown converts to `bool` and to nothing else: `cerastes_old(e)` is no argument of an `int` parameter.
#include <cerastes.h>

CERASTES_PURE int same(const int x)
{
    return x;
}

void keep(const int* const p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(cerastes_reads(*p) && *p == same(cerastes_old(*p)))
{
    (void)p;
}

int main()
{
    const int x = 0;
    keep(&x);
    return x;
}
