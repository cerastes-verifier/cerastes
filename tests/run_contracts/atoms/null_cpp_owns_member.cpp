// expect: error permission @ L21
// twin: tests/run_contracts/atoms.cpp
// run-contracts: 1 stops pre @ L14
// run-contracts: 2 stops pre @ L14
// Mutation: `cerastes::owns(p->first)` over a null pointer.
#include <cerastes.h>

struct pair {
    int first;
    int second;
};

int f(pair* p)
    CERASTES_REQUIRES(cerastes::owns(p->first))
{
    return 1;
}

int main()
{
    return f(nullptr);
}
