// expect: verified
// expect: native-ok
// run-contracts: 1 refused expected initializer before @ L9
// run-contracts: 2 refused expected initializer before @ L9
// A contract before a trailing return type: g++ does not parse it.
#include <cerastes.h>

auto same(const int n)
    CERASTES_REQUIRES(n >= 0) -> int
{
    return n;
}

int main()
{
    return same(0);
}
