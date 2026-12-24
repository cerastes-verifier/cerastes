// expect: error postcondition @ L13
// twin: tests/run_contracts/values.cpp
// run-contracts: 1 ok
// run-contracts: 2 stops post @ L10
// Mutation: `reset` writes 1; a postcondition without a result name.
#include <cerastes.h>

void reset(int* const p)
    CERASTES_PRE(cerastes_owns(*p))
    CERASTES_POST(cerastes_owns(*p) && *p == 0)
{
    *p = 1;
}

int main()
{
    int value = 5;
    reset(&value);
    return value == 1 ? 0 : 1;
}
