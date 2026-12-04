// expect: error permission @ L27
// mode: c23, c++20
// twin: tests/memory/old_loop_entry_given_plain.c
// Pins: 0065 item 14 (D3, audit A4 issue 1): `cerastes_forall(same, a, n + 1)` reads the entry value of `a[n]`, which no range of the function's `requires` owns, although the loop owns `*q` and a trusted callee says `q == a + n`: the entry `permission` row ("reads the entry value of `a[k]`, which no range of the function's `requires` owns") at the invariant; before the fix this ended in a Silicon not.wellformed (exit 3). Its positive form, the same program with `*q == *q` for the quantifier, is old_loop_entry_given_plain.c
// Pre-registered from record 0065 item 14 and audit A4 (build/m4.5e2/s4/auditor-report-A4.md) and il-analyst-report-7 (its C runs table), before any run in this file: one diagnostic at the marked line, both modes
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool same(int k, const int *a, int n)
{
  return !(0 <= k && k < n) || a[k] == cerastes_old(a[k]);
}

/* a trusted callee hands over a cell; another says whether it is the slot after the range */
int *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

bool eq(const int *x, const int *y)
    CERASTES_ENSURES(r, r == (x == y));

void f(int *a, int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n >= 0 && n < 1000)
{
  int *q = get();
  if (eq(q, a + n)) {
    int i = 0;
    CERASTES_INVARIANT(0 <= i && i <= n && q == a + n && cerastes_owns(*q) && cerastes_forall(same, a, n + 1))  // <- here
    CERASTES_DECREASES(n - i)
    while (i < n) {
      i = i + 1;
    }
  }
}
