// expect: error postcondition @ L13
// twin: tests/run_contracts/uninit.cpp
// run-contracts: 1 ok
// run-contracts: 2 stops post @ L10
// Mutation: the place is written with 1.
#include <cerastes.h>

void init(CERASTES_MUST_INIT int* const p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && *p == 0)
{
    *p = 1;
}

int main()
{
    int x;
    init(&x);
    return x == 1 ? 0 : 1;
}
