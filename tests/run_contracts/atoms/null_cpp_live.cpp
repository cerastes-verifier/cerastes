// expect: error permission @ L16
// twin: tests/run_contracts/atoms.cpp
// run-contracts: 1 stops pre @ L9
// run-contracts: 2 stops pre @ L9
// Mutation: `cerastes::live(p)` over a null pointer.
#include <cerastes.h>

int f(const int* p)
    CERASTES_REQUIRES(cerastes::live(p))
{
    return p != nullptr ? 1 : 0;
}

int main()
{
    return f(nullptr);
}
