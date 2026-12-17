// expect: rejected cerastes-unsupported_annotation @ L17
// mode: c23, c++20
// twin: tests/memory/forall_not_eq_char.c
// Pins: 0075 item 14 (question 597): a `cerastes_forall` stays an annotation: in the BODY of a `pure` function (ordinary code), `n == 0 || !cerastes_forall(..)` is refused by the encoder's existing rule (0062 item 3: "cerastes_forall" in the body of a `pure` function), `unsupported_annotation` at the call's line; the lift opens only the `ensures` clause. Corrected after the no-Silicon probe on frozen/q (question 160): the pre-registered tag was `spec_call_in_code`, but R4a does not refuse the call here; the reason is the one above
// Pre-registered from record 0075 item 14 (the 597 lift: a `!cerastes_forall` as the right operand of `||`, the whole `ensures` clause of a read `pure` function), GO-Q, before any run: spec_call_in_code at the call (R4a: a specification function called from ordinary code; the encoder's `pure_body` exclusion is behind it)
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool same_at(size_t k, const char *a, const char *b, size_t i, size_t n)
{
  return !(i <= k && k < n) || a[k] == b[k];
}

CERASTES_PURE bool use(const char *a, const char *b, size_t n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, n))
{
  return n == 0 || !cerastes_forall(same_at, a, b, (size_t)0, n);  // <- here
}
