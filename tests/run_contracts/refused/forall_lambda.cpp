// expect: rejected cerastes-unsupported_annotation @ L8
// run-contracts: 1 refused write cerastes_forall(f, ...) @ L8
// run-contracts: 2 refused write cerastes_forall(f, ...) @ L8
// The lambda form of `forall`: neither `cerastes verify` nor the opt-in reads it.
#include <cerastes.h>

int same(const int n)
    CERASTES_REQUIRES(n >= 0 && cerastes::forall([](int i) { return i == i; }))
{
    return n;
}

int main()
{
    return same(0);
}
