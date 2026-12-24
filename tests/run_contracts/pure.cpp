// expect: verified
// expect: native-ok
// run-contracts: ok
// Pure functions in clauses: with their own contracts, one using another, and a recursive one.
#include <cerastes.h>

CERASTES_PURE int half(const int x)
    CERASTES_REQUIRES(x >= 0)
    CERASTES_ENSURES(r, r >= 0 && r <= x)
{
    return x / 2;
}

// a contract that uses another pure function
CERASTES_PURE int quarter(const int x)
    CERASTES_REQUIRES(x >= 0)
    CERASTES_ENSURES(r, r == half(half(x)))
{
    return half(half(x));
}

CERASTES_PURE int count(const int n)
    CERASTES_REQUIRES(n >= 0)
    CERASTES_ENSURES(r, r == n)
    CERASTES_DECREASES(n)
{
    return n == 0 ? 0 : 1 + count(n - 1);
}

int main()
{
    CERASTES_CHECK(half(10) == 5);
    CERASTES_CHECK(quarter(10) == 2);
    CERASTES_CHECK(count(40) == 40);
    return 0;
}
