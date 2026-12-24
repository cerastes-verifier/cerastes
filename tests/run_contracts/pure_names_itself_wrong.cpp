// expect: rejected undefined_identifier @ L10
// twin: tests/run_contracts/pure.cpp
// run-contracts: 1 stops assert @ L19
// run-contracts: 2 stops assert @ L19
// Mutation: a wrong value: the outer clause is judged.
#include <cerastes.h>

struct counter {
    static int count(const int n)
        CERASTES_REQUIRES(n >= 0 && (n == 0 || count(n - 1) == n - 1))
        CERASTES_ENSURES(r, r == n && (n == 0 || count(n - 1) == n - 1))
    {
        return n == 0 ? 0 : 1 + count(n - 1);
    }
};

int main()
{
    CERASTES_CHECK(counter::count(40) == 41);
    return 0;
}
