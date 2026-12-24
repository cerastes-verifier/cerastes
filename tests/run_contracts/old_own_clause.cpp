// expect: error postcondition @ L14
// twin: tests/run_contracts/old.cpp
// run-contracts: 1 ok
// run-contracts: 2 stops post @ L11
// The mark is one clause's own: the same conjunct in a clause of its own, after the one with the unknown, is reported.
#include <cerastes.h>

void inc(int* const p)
    CERASTES_REQUIRES(cerastes_owns(*p) && *p == -2)
    CERASTES_ENSURES(cerastes_owns(*p) && *p == cerastes_old(*p) + 1)
    CERASTES_ENSURES(*p > 0)
{
    *p += 1;
}

int main()
{
    int v = -2;
    inc(&v);
    return v == -1 ? 0 : 1;
}
