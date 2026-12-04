// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 10, as amended during Part C's code (question 536): a quantifier whose pointer argument is at a VARIABLE offset is rejected (ptr_spec_reject_argument_variable_offset.c); the function that needs it states the quantifier over a second pointer parameter `q` placed by item 7's value form, `q == p + k`, with `k` a parameter. The callee is audit round C-b's probe x11 (build/m4.5e2/audit-C-b/x/x11.c, verified in both modes, 7 s there) with `1` replaced by `k`; the caller is new; the caller's array has `a[0]` above the bound and `a[1..5)` below it, so the call verifies only if the quantifier covers the elements from `k` on, not element 0
// Pre-registered from record 0065 item 10's amendment (question 536; it names x11's `q == p + 1` and says the form with a variable gets a test with Part C's set), before any run: verifies. FROM x11: the predicate `lt100`, the conjunct order (the atom, the value form `q == p + k`, the bounds, then the quantifier over the bare parameter `q`), the `ensures` repeating the atom and the quantifier, the body `(void)p; (void)q; return 0;` (nothing reads through `q`: the callee is not what is new). NEW, each unprobed: `k` a parameter (x11 had the constant 1) in the atom's base `p + k` AND in the value form, with `0 <= k && k <= 100` so that `k + n` cannot overflow; the caller (a local array, `a + k` as the argument with a variable `k`, `q == p + k` at the call, the quantifier over the elements from `k` on). UNSURE, the file's largest unknown (fail closed if wrong; one failure fails the whole positive, split the caller out on the orchestrator's word): the frame of `q`'s reads against `p`'s range atom at the variable offset (`q` has no atom of its own: the lowering places the quantifier's read class over the root block of `q` and its index by `q`'s offset, which I have not read; the record states only that x11 verifies)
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
  int a[5] = {500, 2, 3, 4, 5};
  int k = 1;
  return tail_same(a, a + k, 4, k);
}
