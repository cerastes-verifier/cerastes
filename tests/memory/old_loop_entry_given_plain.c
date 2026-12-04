// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 14 (D3, audit A4 issue 1): the positive form of negative/old_loop_entry_given_equal.c: the same loop owning `*q` with `q == a + n` from a trusted callee, but the invariant says `*q == *q` and names no entry value: verifies. The twin names `cerastes_forall(same, a, n + 1)` and fails at the entry `permission` row
// Pre-registered from record 0065 item 14 and audit A4 (build/m4.5e2/s4/auditor-report-A4.md) and il-analyst-report-7 (its C runs table), before any run in this file: verifies
#include <cerastes.h>
#include <stddef.h>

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
    CERASTES_INVARIANT(0 <= i && i <= n && q == a + n && cerastes_owns(*q) && *q == *q)
    CERASTES_DECREASES(n - i)
    while (i < n) {
      i = i + 1;
    }
  }
}
