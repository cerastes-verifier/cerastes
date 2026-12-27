// expect: rejected cerastes-string @ L16
// twin: tests/run_contracts/atoms_ranges.cpp
// run-contracts: 1 stops pre @ L9
// run-contracts: 2 stops pre @ L9
// Mutation: `cerastes::owns_string(p)` over a null pointer.
#include <cerastes.h>

int f(char* p)
    CERASTES_REQUIRES(cerastes::owns_string(p))
{
    return p[0];
}

int main()
{
    return f(nullptr);
}
