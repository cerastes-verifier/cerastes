// expect: error postcondition @ L13
// twin: tests/run_contracts/old.cpp
// run-contracts: 1 ok
// run-contracts: 2 stops post @ L10
// Mutation: the body leaves the value negative. A conjunct that is false before the unknown is reported.
#include <cerastes.h>

void inc(int* const p)
    CERASTES_REQUIRES(cerastes_owns(*p) && *p == -2)
    CERASTES_ENSURES(cerastes_owns(*p) && *p > 0 && *p == cerastes_old(*p) + 1)
{
    *p += 1;
}

int main()
{
    int v = -2;
    inc(&v);
    return v == -1 ? 0 : 1;
}
