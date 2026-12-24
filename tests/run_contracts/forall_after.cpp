// expect: error postcondition @ L34
// twin: tests/run_contracts/forall.cpp
// run-contracts: ok
// What is lost: a false conjunct after a `cerastes_forall` is not reported, the mark is set before it is read (record 0008, "Amended
// by S17", item 4). `cerastes verify` rejects the program.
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

void zero(char* const a, const size_t n)
    CERASTES_REQUIRES(n > 1 && cerastes_owns_range(a, n))
    CERASTES_ENSURES(cerastes_owns_range(a, n) && cerastes_forall(zero_below, a, n) && a[1] == 0)
{
    a[0] = 0;
}

int main()
{
    char a[3] = {1, 2, 3};
    zero(a, 3);
    return a[1] == 2 ? 0 : 1;
}
