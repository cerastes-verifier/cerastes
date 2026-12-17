// expect: rejected cerastes-unsupported_annotation @ L16
// mode: c23, c++20
// twin: tests/memory/forall_not_eq_char.c
// Pins: 0075 item 14 (question 597, GO-Q): the lift accepts a `cerastes_forall` under `!` only as the right operand of `||` that is the WHOLE `ensures` clause of a read `pure` function; here the whole `ensures` clause of a LEMMA is `n == 0 || !forall(..)` (the left operand is an integer comparison: a lemma cannot take a `bool` parameter, `cerastes-ghost`, so the quantifier's position is the only cause): the context test (a `pure` function that is no lemma) refuses it: unsupported_annotation (message G). Settled by the no-Silicon probe on frozen/q: the lemma contract reaches the encoder and the tag is unsupported_annotation (the first version took a `bool c` parameter and was refused by `cerastes-ghost`: corrected, question 160)
// Pre-registered from record 0075 item 14 (the 597 lift: a `!cerastes_forall` as the right operand of `||`, the whole `ensures` clause of a read `pure` function), GO-Q, before any run: unsupported_annotation at the quantifier of a lemma's `ensures` (the probe table's row 'in the ensures of ... a lemma': G)
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool same_at(size_t k, const char *a, const char *b, size_t i, size_t n)
{
  return !(i <= k && k < n) || a[k] == b[k];
}

CERASTES_LEMMA(void lem(const char *a, const char *b, size_t n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, n))
    CERASTES_ENSURES(n == 0 || !cerastes_forall(same_at, a, b, (size_t)0, n))  // <- here
{
})
