// expect: rejected cerastes-unsupported_expression @ L29
// expect: rejected cerastes-unsupported_expression @ L36
// expect: rejected cerastes-unsupported_expression @ L43
// expect: rejected cerastes-unsupported_expression @ L51
// expect: rejected cerastes-unsupported_expression @ L57
// expect: rejected cerastes-unsupported_annotation @ L66
// expect: rejected cerastes-unsupported_expression @ L79
// expect: rejected cerastes-unsupported_expression @ L87
// expect: rejected cerastes-unsupported_annotation @ L95
// expect: rejected cerastes-unsupported_annotation @ L102
// expect: rejected cerastes-unsupported_expression @ L110
// expect: rejected cerastes-unsupported_expression @ L117
// expect: rejected cerastes-unsupported_annotation @ L124
// expect: rejected cerastes-unsupported_expression @ L130
// mode: c23, c++20
// twin: tests/memory/ptr_spec_forall_offset_args.c
// Pins: 0065 items 7 and 10 (merged from session 2's forall_base_forms, apply_base_forms and forall_check_nested; probe-confirmed by edg-backend report 5 on the gate-open build): the pointer argument of a quantifier or of a pure application may be &a[c], &p[c], a + c, p + c over a base the position accepts: NOT p - c (settled with the advisor, session 3: stays rejected), not a conditional or other nested arithmetic ((a + 1) + 1), not a global array or the result as the base in a contract, not an offset that reads memory, not &x of a cell. One rejected form per function; the function names carry the form (q_ for a quantifier, a_ for an application)
// Added by test-mutator-2 (Task 3 item 4, question 510 settled): `a_nested_global`, `sum_to((g + 1) + 1, 2)` in a check over a GLOBAL array: the constant `g + 1` is built in a check as code builds it, but a nested original is refused as the written form is (the unchanged argument-form test of item 10 applied to the address constant's original expression), in both modes; pre-registered unsupported_expression like q_nested's `(a + 1) + 1` (UNSURE: the tag of an application argument; the cond forms of an application are unsupported_annotation). Pre-registered from record 0065 (Part C), before any run: rejected at each marked line; the drafts merged here and what each was pre-registered as: ptr_spec_reject_forall_base_forms.c: from record 0065 items 8 to 10 (Part C, session 2 draft), before any run: rejected at each marked line (edg-backend report 5 probes a03, a10, a11, a12, a13, a09 (gate open); each row at its clause line) UNSURE: `f_sub` (the `p - c` argument) DEPENDS ON Q3: if the orchestrator says `p - c` is accepted for quantifiers and applications, delete `f_sub` and move its form to the positives || ptr_spec_reject_apply_base_forms.c: from record 0065 items 8 to 10 (Part C, session 2 draft), before any run: rejected at each marked line (edg-backend report 5 probes a24, a32, a26, n03 (gate open)) UNSURE: `f_sub` DEPENDS ON Q3 as in ptr_spec_reject_forall_base_forms.c || ptr_spec_reject_forall_check_nested.c: from record 0065 items 8 to 10 (Part C, session 2 draft), before any run: rejected at each marked line (edg-backend report 5 probes n01, n04, n02 (gate open))
#include <cerastes.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

int g[8];

int q_sub(const int *p, int n)
    CERASTES_REQUIRES(n > 3 && cerastes_reads_range(p, n) && cerastes_forall(nonneg, p - 1, n - 1))  // <- here
{
  (void)p;
  return 0;
}

int q_cond(const int *p, int n)
    CERASTES_REQUIRES(n > 3 && cerastes_reads_range(p, n) && cerastes_forall(nonneg, n > 5 ? p + 1 : p, n - 1))  // <- here
{
  (void)p;
  return 0;
}

int q_global(const int *p, int n)
    CERASTES_REQUIRES(n > 3 && cerastes_reads_range(p, n) && cerastes_forall(nonneg, g + 1, 3))  // <- here
{
  (void)p;
  return 0;
}

const int *q_result(const int *p, int n)
    CERASTES_REQUIRES(n > 3 && cerastes_reads_range(p, n))
    CERASTES_ENSURES(r, cerastes_forall(nonneg, r + 1, 1))  // <- here
{
  return p;
}

int q_memory(const int *p, int *q, int n)
    CERASTES_REQUIRES(n > 3 && cerastes_reads_range(p, n) && cerastes_owns(*q) && cerastes_forall(nonneg, p + *q, 1))  // <- here
{
  (void)p;
  return 0;
}

int q_cell(void)
{
  int x = 1;
  CERASTES_CHECK(cerastes_forall(nonneg, &x, 1));  // <- here
  return x;
}

CERASTES_PURE long long sum_to(const int *a, int n)
    CERASTES_REQUIRES(0 <= n && cerastes_reads_range(a, n))
    CERASTES_ENSURES(r, -2147483648LL * n <= r && r <= 2147483647LL * n)
    CERASTES_DECREASES(n)
{
  return n == 0 ? 0 : sum_to(a, n - 1) + a[n - 1];
}

int a_sub(const int *p, int n)
    CERASTES_REQUIRES(n > 3 && cerastes_reads_range(p, n) && sum_to(p - 1, n - 1) == 0)  // <- here
{
  (void)p;
  return 0;
}

const int *a_result(const int *p, int n)
    CERASTES_REQUIRES(n > 3 && cerastes_reads_range(p, n))
    CERASTES_ENSURES(r, sum_to(r + 1, 1) == 0)  // <- here
{
  return p;
}

int a_cell(void)
{
  int x = 1;
  CERASTES_CHECK(sum_to(&x, 1) == 1);  // <- here
  return x;
}

int a_cond(int c)
{
  int a[4] = {1, 2, 3, 4};
  CERASTES_CHECK(sum_to(c ? &a[1] : a, 2) == 0);  // <- here
  return a[0];
}

int q_cond_ptr(int *p, int n, int c)
    CERASTES_REQUIRES(n > 3 && cerastes_owns_range(p, n))
{
  int *q = p;
  CERASTES_CHECK(cerastes_forall(nonneg, c ? q + 1 : q, 2));  // <- here
  return q[0];
}

int q_nested(int c)
{
  int a[4] = {1, 2, 3, 4};
  CERASTES_CHECK(cerastes_forall(nonneg, (a + 1) + 1, 2));  // <- here
  return a[0] + c;
}

int q_cond_addr(int c)
{
  int a[4] = {1, 2, 3, 4};
  CERASTES_CHECK(cerastes_forall(nonneg, c ? &a[1] : a, 2));  // <- here
  return a[0];
}

int a_nested_global(void)
{
  CERASTES_CHECK(sum_to((g + 1) + 1, 2) == 0);  // <- here
  return 0;
}
