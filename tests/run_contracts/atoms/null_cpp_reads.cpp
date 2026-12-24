// expect: error permission @ L16
// twin: tests/run_contracts/atoms.cpp
// run-contracts: 1 stops pre @ L9
// run-contracts: 2 stops pre @ L9
// Mutation: `cerastes::reads(*p)` over a null pointer.
#include <cerastes.h>

int f(const int* p)
    CERASTES_REQUIRES(cerastes::reads(*p))
{
    return *p;
}

int main()
{
    return f(nullptr);
}
