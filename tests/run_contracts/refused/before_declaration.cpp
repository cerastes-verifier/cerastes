// expect: rejected cerastes-contract_not_after_parameters @ L7
// run-contracts: 1 refused expected constructor @ L7
// run-contracts: 2 refused expected constructor @ L7
// A contract in front of the declaration: C++26 has no such position, and `cerastes verify` refuses it too.
#include <cerastes.h>

CERASTES_REQUIRES(true)
int same(const int x);

int main()
{
    return 0;
}
