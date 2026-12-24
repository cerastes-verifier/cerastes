// expect: error postcondition @ L12
// twin: tests/run_contracts/old_guard.cpp
// run-contracts: 1 ok
// run-contracts: 2 stops post @ L10
// Mutation: a false conjunct before the unknown.
#include <cerastes.h>

int look(const int* const g)
    CERASTES_REQUIRES(cerastes_reads(*g) && 0 <= *g && *g <= 1000)
    CERASTES_ENSURES(cerastes_reads(*g) && *g > 0 && (cerastes_old(*g) == 0 || 100 / *g <= 100))
{
    return *g;
}

int main()
{
    int g = 0;
    return look(&g);
}
