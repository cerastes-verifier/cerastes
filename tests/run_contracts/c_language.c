// expect: verified
// expect: native-ok
// run-contracts: ok
// run-contracts: 3 ok
// In C the opt-in does nothing (C has no contracts), whatever its value.
#include <cerastes.h>

int half(int n)
    CERASTES_REQUIRES(n >= 0)
    CERASTES_ENSURES(r, r == n / 2)
{
    return n / 2;
}

int main(void)
{
    return half(4) == 2 ? 0 : 1;
}
