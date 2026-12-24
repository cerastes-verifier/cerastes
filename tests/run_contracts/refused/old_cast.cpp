// expect: verified
// expect: native-ok
// run-contracts: 1 ok
// run-contracts: 2 refused static_cast @ L10
// An unknown converts to `bool` only, a cast to another type does not compile.
#include <cerastes.h>

void keep(const int* const p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(cerastes_reads(*p) && static_cast<long>(*p) == static_cast<long>(cerastes_old(*p)))
{
    (void)p;
}

int main()
{
    const int x = 0;
    keep(&x);
    return x;
}
