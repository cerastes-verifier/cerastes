// expect: rejected cerastes-unsupported_annotation @ L16
// mode: c++20
// twin: tests/memory/forall_not_eq_char.c
// Pins: 0075 item 14 (question 597): the lift accepts a `cerastes_forall` under `!` only as the right operand of `||` in a read `pure` function's `ensures`; the C++ spelling `cerastes::forall` stays refused in verify mode (0061 item 2, `"cerastes::forall" is not read when verifying`): write `cerastes_forall`; unsupported_annotation. The arguments are the `size_t` variables `i`, `n`: with a literal `0` (or `(size_t)0`) for `i` the C++ spelling's argument is a temporary and the front end refuses first with `unsupported_annotation_expression` (an existing behaviour of `cerastes::forall`, not of the lift)
// Pre-registered from record 0075 item 14 (the 597 lift: a `!cerastes_forall` as the right operand of `||` in a read `pure` function's `ensures`), before the code: unsupported_annotation at the quantifier (the position the lift does not accept)
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool same_at(size_t k, const char *a, const char *b, size_t i, size_t n)
{
  return !(i <= k && k < n) || a[k] == b[k];
}

CERASTES_PURE bool use(const char *a, const char *b, size_t i, size_t n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, n))
    CERASTES_ENSURES(r, r || !cerastes::forall(same_at, a, b, i, n))  // <- here
{
  return true;
}
