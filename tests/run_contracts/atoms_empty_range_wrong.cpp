// expect: error permission @ L17
// twin: tests/run_contracts/atoms_empty_range.cpp
// run-contracts: 1 stops pre @ L9
// run-contracts: 2 stops pre @ L9
// Mutation: a null pointer with a count of 3.
#include <cerastes.h>

int sum_c(const int* p, const int n)
    CERASTES_REQUIRES(n == 0 || cerastes_reads_range(p, n))
    CERASTES_REQUIRES(n >= 0)
{
    return n == 0 ? 0 : p[0];
}

int main()
{
    return sum_c(nullptr, 3);
}
