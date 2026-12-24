// expect: error check @ L19
// twin: tests/run_contracts/values.cpp
// run-contracts: 1 stops assert @ L19
// run-contracts: 2 stops assert @ L19
// Mutation: the loop stops one short, so the check after it is false. The check runs at both levels.
#include <cerastes.h>

int twice(const int n)
    CERASTES_REQUIRES(0 < n && n <= 100)
{
    int sum = 0;
    int i = 0;
    CERASTES_INVARIANT(0 <= i && i <= n - 1 && sum == 2 * i)
    CERASTES_DECREASES(n - i)
    while (i < n - 1) {
        ++i;
        sum += 2;
    }
    CERASTES_CHECK(i == n);
    return sum;
}

int main()
{
    return twice(4) == 6 ? 0 : 1;
}
