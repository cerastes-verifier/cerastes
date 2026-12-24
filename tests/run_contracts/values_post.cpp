// expect: error postcondition @ L15
// twin: tests/run_contracts/values.cpp
// run-contracts: 1 ok
// run-contracts: 2 stops post @ L10
// Mutation: the upper bound is forgotten, so the result leaves the range. Only level 2 runs postconditions.
#include <cerastes.h>

int clamp(const int x, const int lo, const int hi)
    CERASTES_REQUIRES(lo <= hi)
    CERASTES_ENSURES(r, lo <= r && r <= hi)
{
    if (x < lo) {
        return lo;
    }
    return x;
}

int main()
{
    int value = clamp(5, 0, 3);
    return value == 5 ? 0 : 1;
}
