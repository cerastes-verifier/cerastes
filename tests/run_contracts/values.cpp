// expect: verified
// expect: native-ok
// run-contracts: ok
// Contracts that also run (decision 0008, "Amended by S17"): preconditions, checks and postconditions with and without a result name, over a
// loop. Every clause holds at both levels, so the program runs silently.
#include <cerastes.h>

int clamp(const int x, const int lo, const int hi)
    CERASTES_REQUIRES(lo <= hi)
    CERASTES_ENSURES(r, lo <= r && r <= hi)
    CERASTES_ENSURES(r, r == (x < lo ? lo : (x > hi ? hi : x)))
{
    if (x < lo) {
        return lo;
    }
    if (x > hi) {
        return hi;
    }
    return x;
}

void reset(int* const p)
    CERASTES_PRE(cerastes_owns(*p))
    CERASTES_POST(cerastes_owns(*p) && *p == 0)
{
    *p = 0;
}

int twice(const int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 2 * n)
{
    int sum = 0;
    int i = 0;
    CERASTES_INVARIANT(0 <= i && i <= n && sum == 2 * i)
    CERASTES_DECREASES(n - i)
    while (i < n) {
        ++i;
        sum += 2;
    }
    CERASTES_CHECK(i == n);
    return sum;
}

int main()
{
    int value = clamp(5, 0, 3);
    CERASTES_CHECK(value == 3);
    reset(&value);
    const int eight = twice(4);
    CERASTES_CHECK(value == 0 && eight == 8);
    return eight == 8 ? 0 : 1;
}
