// expect: verified
// expect: native-ok
// run-contracts: 1 refused invalid conversion @ L17
// run-contracts: 2 refused invalid conversion @ L17
// A name is `const` inside a C++26 contract, so the address of a local does not convert to a pointer to non-`const`.
#include <cerastes.h>

CERASTES_PURE bool zero(int* p)
    CERASTES_REQUIRES(cerastes_reads(*p))
{
    return *p == 0;
}

int main()
{
    int x[1] = {0};
    CERASTES_CHECK(zero(x));
    return x[0];
}
