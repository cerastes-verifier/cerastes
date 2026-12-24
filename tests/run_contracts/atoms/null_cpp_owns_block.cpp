// expect: error permission @ L19
// twin: tests/run_contracts/atoms.cpp
// run-contracts: 1 stops pre @ L11
// run-contracts: 2 stops pre @ L11
// Mutation: `cerastes::owns_block(p)` over a null pointer.
#include <cerastes.h>

#include <stdlib.h>

int f(int* p)
    CERASTES_REQUIRES(cerastes::owns_block(p))
{
    free(p);
    return 0;
}

int main()
{
    return f(nullptr);
}
