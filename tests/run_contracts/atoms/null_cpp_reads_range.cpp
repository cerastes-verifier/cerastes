// expect: error permission @ L16
// twin: tests/run_contracts/atoms_ranges.cpp
// run-contracts: 1 stops pre @ L9
// run-contracts: 2 stops pre @ L9
// Mutation: `cerastes::reads_range(p, 1)` over a null pointer.
#include <cerastes.h>

int f(const int* p)
    CERASTES_REQUIRES(cerastes::reads_range(p, 1))
{
    return p[0];
}

int main()
{
    return f(nullptr);
}
