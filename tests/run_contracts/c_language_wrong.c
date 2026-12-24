// expect: error precondition @ L16
// twin: tests/run_contracts/c_language.c
// run-contracts: ok
// Mutation: the precondition is broken; in C nothing runs it.
#include <cerastes.h>

int half(int n)
    CERASTES_REQUIRES(n >= 0)
    CERASTES_ENSURES(r, r == n / 2)
{
    return n / 2;
}

int main(void)
{
    return half(-4) == -2 ? 0 : 1;
}
