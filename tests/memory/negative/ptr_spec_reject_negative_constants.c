// expect: rejected cerastes-unsupported_annotation @ L26
// expect: rejected cerastes-unsupported_annotation @ L33
// expect: rejected cerastes-unsupported_annotation @ L40
// expect: rejected cerastes-unsupported_annotation @ L47
// expect: rejected cerastes-unsupported_annotation @ L54
// mode: c23, c++20
// twin: tests/memory/ptr_spec_range_offset_var.c
// Pins: 0065 items 1, 8 and 10 (settled with the advisor, session 3): a CONSTANT NEGATIVE offset in an atom's base (owns_range(&p[-1], n), owns_range(p + -1, n), owns(p[-1])) and in a quantifier's or a pure application's pointer argument (&p[-1], p + -1) is rejected at its C line (M8). The value form `result == p + -1` is NOT rejected (item 7: its bound row is an obligation of the position: ptr_spec_result_add.c's step_back and ptr_spec_result_add_bound_wrong.c's back_unroomed); a SYMBOLIC k that may be negative is accepted and its caller twin fails at the call's shape row (ptr_spec_range_offset_neg_k_wrong.c)
// Pre-registered from record 0065 and session 3, settled with the advisor, before any run: rejected at each marked line. UNSURE ON EVERY ROW: the tag (unsupported_annotation is the draft's guess from the atom's refusals; a quantifier argument has drawn unsupported_expression for `a + 1` and unsupported_annotation for `&a[1]`) and the STAGE that refuses (the encoder's own position test, which the advisor's answer asks edg-backend to add, or the checker): the first run on the joined build decides under question 160. Kept in a file of their own so that a refusal at another stage cannot mask the probe-confirmed pins
#include <cerastes.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

CERASTES_PURE long long sum_to(const int *a, int n)
    CERASTES_REQUIRES(0 <= n && cerastes_reads_range(a, n))
    CERASTES_ENSURES(r, -2147483648LL * n <= r && r <= 2147483647LL * n)
    CERASTES_DECREASES(n)
{
  return n == 0 ? 0 : sum_to(a, n - 1) + a[n - 1];
}

int neg_range_addr(int *p, int n)
    CERASTES_REQUIRES(n > 3 && cerastes_owns_range(&p[-1], n))  // <- here
{
  (void)p;
  return 0;
}

int neg_range_add(int *p, int n)
    CERASTES_REQUIRES(n > 3 && cerastes_owns_range(p + -1, n))  // <- here
{
  (void)p;
  return 0;
}

int neg_elem(int *p, int n)
    CERASTES_REQUIRES(n > 3 && cerastes_owns(p[-1]))  // <- here
{
  (void)p;
  return 0;
}

int neg_quantifier(const int *p, int n)
    CERASTES_REQUIRES(n > 3 && cerastes_reads_range(p, n) && cerastes_forall(nonneg, p + -1, n - 1))  // <- here
{
  (void)p;
  return 0;
}

int neg_apply(const int *p, int n)
    CERASTES_REQUIRES(n > 3 && cerastes_reads_range(p, n) && sum_to(&p[-1], 1) == 0)  // <- here
{
  (void)p;
  return 0;
}
