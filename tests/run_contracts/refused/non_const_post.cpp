// expect: verified
// expect: native-ok
// run-contracts: 1 ok
// run-contracts: 2 refused a value parameter used in a postcondition must be const @ L9
// C++26 wants a by-value parameter that a `post` names to be `const`; level 1 has no `post`.
#include <cerastes.h>

int same(int n)
    CERASTES_ENSURES(r, r == n)
{
    return n;
}

int main()
{
    return same(0);
}
