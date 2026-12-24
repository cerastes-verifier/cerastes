// expect: rejected cerastes-unsupported_declaration @ L9
// expect: rejected cerastes-unsupported_annotation @ L16
// run-contracts: 1 ok
// run-contracts: 2 refused invalid operands @ L16
// A bare comma in a postcondition without a result name reads as `(name, clause)`. `cerastes verify` does not read a template
// `pure` function; put parentheses around the clause.
#include <cerastes.h>

template <int A, int B>
CERASTES_PURE bool both(const int x)
{
    return x >= A && x >= B;
}

int same(const int n)
    CERASTES_ENSURES(both<1, 2>(n))
{
    return n;
}

int main()
{
    return same(3) - 3;
}
