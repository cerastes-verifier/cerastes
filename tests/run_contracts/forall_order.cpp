// expect: error postcondition @ L40
// twin: tests/run_contracts/forall.cpp
// run-contracts: 1 ok
// run-contracts: 2 stops post @ L31
// Mutation: the wrong count is returned. A conjunct that is false before the `forall` is reported.
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool zero_below(const size_t k, const char* const a, const size_t n)
{
    return !(k < n) || a[k] == 0;
}

CERASTES_PURE bool same_at(const size_t k, const char* const a, const char* const b, const size_t i, const size_t n)
{
    return !(i <= k && k < n) || a[k] == b[k];
}

// a `!cerastes_forall` as the right operand of `||` of a pure function's `ensures`
CERASTES_PURE bool eq(const char* const a, const char* const b, const size_t i, const size_t n)
    CERASTES_REQUIRES(i <= n && cerastes_reads_range(a, n) && cerastes_reads_range(b, n))
    CERASTES_ENSURES(r, !r || cerastes_forall(same_at, a, b, i, n))
    CERASTES_ENSURES(r, r || !cerastes_forall(same_at, a, b, i, n))
    CERASTES_DECREASES(n - i)
{
    return i == n || (a[i] == b[i] && eq(a, b, i + 1, n));
}

size_t zero(char* const a, const size_t n)
    CERASTES_REQUIRES(n > 0 && cerastes_owns_range(a, n))
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && r == n && cerastes_forall(zero_below, a, n))
{
    size_t i = 0;
    CERASTES_INVARIANT(i <= n && cerastes_forall(zero_below, a, i))
    CERASTES_DECREASES(n - i)
    while (i < n) {
        a[i] = 0;
        ++i;
    }
    return 0;
}

int main()
{
    char a[3] = {1, 2, 3};
    return zero(a, 3) == 0 ? 0 : 1;
}
