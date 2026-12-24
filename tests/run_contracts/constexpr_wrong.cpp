// expect: rejected cerastes-unsupported_declaration @ L9
// twin: tests/run_contracts/values.cpp
// run-contracts: 1 stops pre @ L10
// run-contracts: 2 stops pre @ L10
// Mutation: a run-time call out of range; the contract is judged at run time.  The argument is not a constant at the call: g++ folds
// a call of a `constexpr` function with constant arguments at -O1 and above and then runs none of its contracts.
#include <cerastes.h>

constexpr int twice(const int n)
    CERASTES_REQUIRES(0 <= n && n < 100)
    CERASTES_ENSURES(r, r == n + n)
{
    return 2 * n;
}

int call(const int n)
{
    return twice(n);
}

int main()
{
    return call(200) == 400 ? 0 : 1;
}
