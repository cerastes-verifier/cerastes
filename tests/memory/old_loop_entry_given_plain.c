// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 14 (D3, audit A4 issue 1): the positive form of negative/old_loop_entry_given_equal.c: a loop owning `*q` with `q == a + n`, where the cell `*b` is owned beside the range `a[0..n)` and `b == a + n` (the function's own `requires`), but the invariant says `*q == *q` and names no entry value: verifies. The twin names `cerastes_forall(same, a, n + 1)` and fails at the entry `permission` row
// Rewritten in M4.6 session 9 (question 663, the owner's answer (a); decision 0037 item 12 as amended): the premise `q == a + n && owns(*q)` came from two trusted declarations, one of which, `eq(x, y)` with `r == (x == y)`, is a comparison of two inputs read as a value that the amended rule refuses (negative/reject_trusted_ptr_cmp_loop_eq.c keeps that form). The premise now comes from the function's own `requires`, which callers prove; verdict and cause are unchanged
// Pre-registered from record 0065 item 14 and audit A4 (build/m4.5e2/s4/auditor-report-A4.md) and il-analyst-report-7 (its C runs table), before any run in this file: verifies; the rewrite's expectation is the old file's, unchanged (first run of the rewrite on frozen/base: verified, both modes)
#include <cerastes.h>
#include <stddef.h>

void f([[maybe_unused]] int *a, int n, int *b)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n >= 0 && n < 1000 && cerastes_owns(*b) && b == a + n)
{
  [[maybe_unused]] int *q = b;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && q == a + n && cerastes_owns(*q) && *q == *q)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i = i + 1;
  }
}
