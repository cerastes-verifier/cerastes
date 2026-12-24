// expect: error precondition @ L17
// twin: tests/run_contracts/values.cpp
// run-contracts: 1 stops pre @ L9
// run-contracts: 2 stops pre @ L9
// Mutation: the `CERASTES_PRE` spelling of a precondition, broken.
#include <cerastes.h>

void reset(int* const p)
    CERASTES_PRE(cerastes_owns(*p) && *p > 0)
{
    *p = 0;
}

int main()
{
    int value = 0;
    reset(&value);
    return value;
}
