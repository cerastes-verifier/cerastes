// expect: verified
// expect: native-ok
// run-contracts: ok
// `cerastes_forall` is not run: it sets the mark and answers true, in a precondition, a postcondition, a loop invariant and a pure
// function's `ensures` with its `!cerastes_forall`.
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
    CERASTES_REQUIRES(n > 0 && cerastes_owns_range(a, n))
    CERASTES_ENSURES(cerastes_owns_range(a, n) && cerastes_forall(zero_below, a, n))
{
    size_t i = 0;
    CERASTES_INVARIANT(i <= n && cerastes_forall(zero_below, a, i))
    CERASTES_DECREASES(n - i)
    while (i < n) {
        a[i] = 0;
        ++i;
    }
}

int main()
{
    char a[3] = {1, 2, 3};
    char b[3] = {0, 0, 0};
    zero(a, 3);
    CERASTES_CHECK(eq(a, b, 0, 3));
    return a[2] == 0 && b[2] == 0 ? 0 : 1;
}
