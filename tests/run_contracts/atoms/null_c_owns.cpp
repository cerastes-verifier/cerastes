// expect: error permission @ L16
// twin: tests/run_contracts/atoms.cpp
// run-contracts: 1 stops pre @ L9
// run-contracts: 2 stops pre @ L9
// Mutation: `cerastes_owns(*p)` over a null pointer.
#include <cerastes.h>

int f(int* p)
    CERASTES_REQUIRES(cerastes_owns(*p))
{
    return 1;
}

int main()
{
    return f(nullptr);
}
