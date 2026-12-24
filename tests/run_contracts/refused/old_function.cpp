// expect: verified
// expect: native-ok
// run-contracts: 1 ok
// run-contracts: 2 refused write cerastes_old(e) @ L10
// `cerastes::old` as a function would evaluate its argument at exit: the opt-in deletes it.
#include <cerastes.h>

void same(const int* const p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(cerastes_reads(*p) && *p == cerastes::old(*p))
{
    (void)p;
}

int main()
{
    const int x = 0;
    same(&x);
    return x;
}
