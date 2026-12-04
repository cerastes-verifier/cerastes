// expect: error precondition @ L28
// mode: c23, c++20
// twin: tests/memory/ptr_spec_second_pointer_value.c
// Pins: 0065 item 10, as amended during Part C's code (question 536): the twin of ptr_spec_second_pointer_value.c whose caller's array does not have the property from `k` on (`a[2]` is 300, not below 100: the quantifier over `a + k` fails for the elements `a[1..5)`): `precondition` at the call; the callee verifies as in the positive
// Pre-registered from record 0065 item 10's amendment (question 536), before any run: precondition at the call. UNSURE: one error only (the value form `q == p + k` and the atom hold at the call; only the quantified conjunct fails); the line (the call's line, a single-line statement)
#include <cerastes.h>

CERASTES_PURE bool lt100(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] < 100;
}

int tail_same(const int *p, const int *q, int n, int k)
    CERASTES_REQUIRES(cerastes_reads_range(p + k, n) && q == p + k && 0 <= k && k <= 100 && 1 <= n && n <= 100 && cerastes_forall(lt100, q, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p + k, n) && cerastes_forall(lt100, q, n))
{
  (void)p;
  (void)q;
  (void)n;
  (void)k;
  return 0;
}

int caller(void)
{
  int a[5] = {1, 2, 300, 4, 5};
  int k = 1;
  return tail_same(a, a + k, 4, k);  // <- here
}
