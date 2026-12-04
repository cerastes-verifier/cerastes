// expect: rejected cerastes-unsupported_expression @ L18
// expect: rejected cerastes-unsupported_expression @ L34
// expect: rejected cerastes-unsupported_expression @ L44
// expect: rejected cerastes-unsupported_expression @ L45
// expect: rejected cerastes-unsupported_expression @ L46
// mode: c23, c++20
// twin: tests/memory/ptr_spec_forall_offset_args.c
// Pins: 0065 item 10, as amended during Part C's code (question 536, fail closed): the offset of a quantifier's or a `pure` application's pointer argument is an integer constant; `p + k` and `&p[k]` with a variable `k` are rejected at their C line (M8). One form per line: a quantifier in a `requires` (`q_requires`), an application in an `ensures` (`a_ensures`), and in a `check` a quantifier over `p + k`, an application over `&p[k]` and a quantifier over `&p[k]`. The function that needs the form states the quantifier over a second pointer parameter placed by item 7's value form: ptr_spec_second_pointer_value.c (verified) and its twin
// Pre-registered from record 0065 item 10's amendment (question 536) and edg-backend report 13's ad hoc probe w1.c (check.cpp's refusal, "... at an offset that is not written as an integer constant (a number or a named constant, as in `p + 1`; not `p + k`, `p + (2 - 1)` or `p + true`: record 0065 item 10, `p + c` with a constant `c`; a variable offset is M8)"; seen on the joined candidate's encoder for the quantifier and the application, in a requires and a check, both modes), before any run: rejected at each marked line. UNSURE: the tag (unsupported_expression as in w1.c's output; the other argument refusals of this item use unsupported_expression for `p - c` and unsupported_annotation for `&x`), the line of the ensures row (the clause's line), and whether the `&p[k]` spelling draws the same refusal as `p + k` (the probe's check used `&p[k]` for the application only)
#include <cerastes.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

int q_requires(const int *p, int n, int k)
    CERASTES_REQUIRES(0 <= k && k < n && cerastes_reads_range(p, n) && cerastes_forall(nonneg, p + k, n - k))  // <- here
{
  (void)p;
  return k;
}

CERASTES_PURE long long sum_to(const int *a, int n)
    CERASTES_REQUIRES(0 <= n && cerastes_reads_range(a, n))
    CERASTES_ENSURES(r, -2147483648LL * n <= r && r <= 2147483647LL * n)
    CERASTES_DECREASES(n)
{
  return n == 0 ? 0 : sum_to(a, n - 1) + a[n - 1];
}

int a_ensures(const int *p, int n, int k)
    CERASTES_REQUIRES(0 <= k && k < n && cerastes_reads_range(p, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && sum_to(p + k, n - k) == 0)  // <- here
{
  (void)p;
  return k;
}

int in_check(const int *p, int n, int k)
    CERASTES_REQUIRES(0 <= k && k < n && n < 8 && cerastes_reads_range(p, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n))
{
  CERASTES_CHECK(cerastes_forall(nonneg, p + k, n - k));  // <- here
  CERASTES_CHECK(sum_to(&p[k], n - k) == 0);  // <- here
  CERASTES_CHECK(cerastes_forall(nonneg, &p[k], n - k));  // <- here
  return k;
}
