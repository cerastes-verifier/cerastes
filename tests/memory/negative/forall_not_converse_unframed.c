// expect: error permission @ L16
// mode: c23, c++20
// twin: tests/memory/forall_not_trivial.c
// Pins: 0075 item 14 (part-q-vir.md section 5, `negq_unframed_read`): the one conjunct `n <= m` of the `requires` becomes `m < n`, so `b` is held for fewer elements than the quantified function reads (`b[k]`, `k < n`): the framing row of the negated clause is asked for every `k` of the path and fails: permission at the `ensures` clause that holds the quantifier (the note is at the read in `same_at`)
// Pre-registered from record 0075 item 14 (the 597 lift: a `!cerastes_forall` as the right operand of `||`, the whole `ensures` clause of a read `pure` function), GO-Q, before any run: permission at the clause (part-q-vir.md section 6: the site of the quantifier)
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool same_at(size_t k, const char *a, const char *b, size_t i, size_t n)
{
  return !(i <= k && k < n) || a[k] == b[k];
}

CERASTES_PURE bool anything([[maybe_unused]] const char *a, [[maybe_unused]] const char *b, [[maybe_unused]] size_t i, [[maybe_unused]] size_t n, [[maybe_unused]] size_t m)
    CERASTES_REQUIRES(i <= n && m < n && cerastes_reads_range(a, n) && cerastes_reads_range(b, m))
    CERASTES_ENSURES(r, r || !cerastes_forall(same_at, a, b, i, n))  // <- here
{
  return true;
}
