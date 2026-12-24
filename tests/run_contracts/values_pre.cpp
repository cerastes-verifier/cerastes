// expect: error precondition @ L19
// twin: tests/run_contracts/values.cpp
// run-contracts: 1 stops pre @ L9
// run-contracts: 2 stops pre @ L9
// Mutation: the caller passes an empty range, so `lo <= hi` is false.
#include <cerastes.h>

int clamp(const int x, const int lo, const int hi)
    CERASTES_REQUIRES(lo <= hi)
{
    if (x < lo) {
        return lo;
    }
    return x > hi ? hi : x;
}

int main()
{
    int value = clamp(5, 3, 0);
    return value == 0 ? 0 : 1;
}
