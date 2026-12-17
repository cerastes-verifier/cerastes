// expect: rejected cerastes-unsupported_annotation @ L19
// mode: c23, c++20
// twin: tests/memory/forall_not_eq_char.c
// Pins: 0075 item 14 (question 597): the lift accepts a `cerastes_forall` under `!` only as the right operand of `||` in a read `pure` function's `ensures`; here the whole loop invariant is `c || !forall(..)` (the right operand of `||`): unsupported_annotation
// Pre-registered from record 0075 item 14 (the 597 lift: a `!cerastes_forall` as the right operand of `||` in a read `pure` function's `ensures`), before the code: unsupported_annotation at the quantifier (the position the lift does not accept)
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool same_at(size_t k, const char *a, const char *b, size_t i, size_t n)
{
  return !(i <= k && k < n) || a[k] == b[k];
}

void use(const char *a, const char *b, size_t n, bool c)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, n))
    CERASTES_ENSURES(cerastes_reads_range(a, n) && cerastes_reads_range(b, n))
{
  size_t i = 0;
  CERASTES_INVARIANT(c || !cerastes_forall(same_at, a, b, (size_t)0, i))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i++;
  }
}
