// expect: rejected cerastes-unsupported_annotation @ L16
// mode: c23, c++20
// twin: tests/memory/forall_not_eq_char.c
// Pins: 0075 item 14 (question 597, GO-Q): the lift accepts a `cerastes_forall` under `!` only as the right operand of `||` that is the WHOLE `ensures` clause of a read `pure` function; here both clauses of the helper are written as ONE clause, `(!r || forall(..)) && (r || !forall(..))`: the `||` with the negation is a conjunct, not the whole clause (write two `CERASTES_ENSURES`): unsupported_annotation (message G)
// Pre-registered from record 0075 item 14 (the 597 lift: a `!cerastes_forall` as the right operand of `||`, the whole `ensures` clause of a read `pure` function), GO-Q, before any run: unsupported_annotation at the quantifier (the position the lift does not accept; the text is the generic message G or L of the encoder's probe table, no message changes)
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool same_at(size_t k, const char *a, const char *b, size_t i, size_t n)
{
  return !(i <= k && k < n) || a[k] == b[k];
}

CERASTES_PURE bool use(const char *a, const char *b, size_t n, bool c)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, n))
    CERASTES_ENSURES(r, (!r || cerastes_forall(same_at, a, b, (size_t)0, n)) && (r || !cerastes_forall(same_at, a, b, (size_t)0, n)))  // <- here
{
  return true;
}
