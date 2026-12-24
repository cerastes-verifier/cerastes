// expect: error postcondition @ L13
// twin: tests/run_contracts/old.cpp
// run-contracts: ok
// What is lost (record 0008, "Amended by S17", item 7): the same wrong value behind the unknown, `*p > 0` written after it: the
// mark is set before it is read, so the program runs through. `cerastes verify` rejects it.
#include <cerastes.h>

void inc(int* const p)
    CERASTES_REQUIRES(cerastes_owns(*p) && *p == -2)
    CERASTES_ENSURES(cerastes_owns(*p) && *p == cerastes_old(*p) + 1 && *p > 0)
{
    *p += 1;
}

int main()
{
    int v = -2;
    inc(&v);
    return v == -1 ? 0 : 1;
}
