// expect: rejected cerastes-unsupported_expression @ L38
// expect: rejected cerastes-unsupported_expression @ L48
// expect: rejected cerastes-unsupported_expression @ L58
// expect: rejected cerastes-unsupported_expression @ L65
// expect: rejected cerastes-unsupported_expression @ L72
// expect: rejected cerastes-unsupported_expression @ L80
// expect: rejected cerastes-unsupported_expression @ L87
// expect: rejected cerastes-unsupported_expression @ L95
// expect: rejected cerastes-unsupported_expression @ L106
// expect: rejected cerastes-unsupported_expression @ L123
// expect: rejected cerastes-unsupported_expression @ L131
// expect: rejected cerastes-unsupported_expression @ L136
// mode: c23, c++20
// twin: tests/memory/ptr_spec_apply_quantified_callee_second_pointer.c
// Pins: 0065 item 10, the paragraph "Amended before the code (session 3, 2026-12-04; question 543)": a `pure` application whose pointer argument is at an offset (`p + 1`, `&p[1]`, `a + 1`, `1 + a`, a global array plus a constant) is rejected at the application's C line when the callee's contract holds a `cerastes_forall` (M8), whatever the clause reads: here `firstnn`, whose requires quantifies over `a[0..n)` and indexes every read (the shape the first repair accepted and the second round found an internal error beside), and `only_ens`, whose quantified clause is in its ENSURES. One row per application: in a `requires`, in an `ensures`, in a `check` (`a + 1`, `&a[1]`, `1 + a`, a global array plus a constant, the callee with the clause in its ensures), in a loop invariant and in a do-once invariant. What is accepted instead is the second pointer, `q == p + 1 && firstnn(q, n - 1)`, or a pointer variable `q = a + 1`: ptr_spec_apply_quantified_callee_second_pointer.c (verified) and its twin. Its sibling for a callee whose quantified read is not indexed by the bound variable is ptr_spec_reject_apply_unindexed_read.c | Pre-registered from record 0065 item 10's paragraph (question 543) and il-analyst report 18's probes (x02a, x05a, x05n, x05r, x05s, x05t: every one exit 2 at the application's line), before any run in this file: one rejected row per application, tag cerastes-unsupported_expression; both modes
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}
CERASTES_PURE int firstnn(const int *a, [[maybe_unused]] int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n))
    CERASTES_ENSURES(r, r >= 0)
{
  return a[0];
}

CERASTES_PURE int only_ens([[maybe_unused]] const int *a, [[maybe_unused]] int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && n == 0)
    CERASTES_ENSURES(r, cerastes_forall(nonneg, a, n))
{
  return 5;
}

static int g[4] = {9, 1, 2, 3};

int in_requires(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && firstnn(p + 1, n - 1) >= 0)  // <- here
    CERASTES_ENSURES(r, cerastes_reads_range(p, n))
{
  (void)p;
  (void)n;
  return 0;
}

int in_ensures(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && firstnn(&p[1], n - 1) >= 0)  // <- here
{
  (void)p;
  (void)n;
  return 0;
}

int in_check(void)
{
  int a[4] = {-1, 2, 3, 4};
  CERASTES_CHECK(firstnn(a + 1, 3) == 2);  // <- here
  return a[0];
}

int in_check_address(void)
{
  int a[4] = {-1, 2, 3, 4};
  CERASTES_CHECK(firstnn(&a[1], 3) == 2);  // <- here
  return a[0];
}

int in_check_constant_first(void)
{
  int a[4] = {-1, 2, 3, 4};
  CERASTES_CHECK(firstnn(1 + a, 3) == 2);  // <- here
  return a[0];
}

int in_check_global(void)
    CERASTES_REQUIRES(cerastes_reads(g))
    CERASTES_ENSURES(r, cerastes_reads(g))
{
  CERASTES_CHECK(firstnn(g + 1, 3) >= 0);  // <- here
  return g[0];
}

int in_check_ensures_clause(void)
{
  int a[4] = {0, 5, 3, 4};
  CERASTES_CHECK(only_ens(a + 1, 0) == 5);  // <- here
  return a[0];
}

int in_invariant(void)
{
  int a[4] = {-1, 2, 3, 4};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && firstnn(a + 1, 3) == 2)  // <- here
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i++;
  }
  return a[0];
}

int in_do_once(void)
{
  int a[4] = {-1, 2, 3, 4};
  CERASTES_INVARIANT(firstnn(a + 1, 3) == 2)  // <- here
  do {
    a[0] = 9;
  } while (0);
  return a[0];
}

CERASTES_PURE int mu(const int *a, const int *u, [[maybe_unused]] int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n))
{
  return u == a ? a[0] : -1;
}

int unnamed_offset_check(void)
{
  int a[4] = {9, 1, 2, 3};
  int a2[4] = {5, 6, 7, 8};
  CERASTES_CHECK(mu(a, a2 + 1, 3) == -1);  // <- here
  return a[0] + a2[0];
}

int unnamed_address_check(void)
{
  int a[4] = {9, 1, 2, 3};
  int a2[4] = {5, 6, 7, 8};
  CERASTES_CHECK(mu(a, &a2[1], 3) == -1);  // <- here
  return a[0] + a2[0];
}

int unnamed_offset_contract(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(nonneg, p, n) && mu(p, p + 1, n) == -1)  // <- here
    CERASTES_ENSURES(r, cerastes_reads_range(p, n))
{
  (void)p;
  (void)n;
  return 0;
}
