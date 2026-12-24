// expect: verified
// expect: native-ok
// run-contracts: 1 ok
// run-contracts: 2 refused no match for @ L10
// An unknown is no index of an ordinary array.
#include <cerastes.h>

void keep(const int* const a, const int i)
    CERASTES_REQUIRES(0 <= i && i < 4 && cerastes_reads_range(a, 4))
    CERASTES_ENSURES(cerastes_reads_range(a, 4) && a[i] == a[cerastes_old(i)])
{
    (void)a;
    (void)i;
}

int main()
{
    const int a[4] = {0, 0, 0, 0};
    keep(a, 1);
    return a[1];
}
