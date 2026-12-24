// expect: verified
// expect: native-ok
// run-contracts: 1 refused declaration adds contracts @ L10
// run-contracts: 2 refused declaration adds contracts @ L10
// A contract on a later declaration only: C++26 wants it on the first one.
#include <cerastes.h>

int same(const int n);

int same(const int n)
    CERASTES_REQUIRES(n >= 0)
{
    return n;
}

int main()
{
    return same(0);
}
