// expect: error pointer-comparison @ L10
// mode: c23, c++20
// twin: tests/memory/ptr_spec_diff_value.c
// Pins: 0065 item 7: (the twin of advance_ordered in the positive, with p <= r dropped) r - p without p <= r (or any statement that puts r and p in one object) before it: the one-object row of the difference fails at the ensures clause (a bodiless declaration, so no body's own rows)
// Pre-registered from record 0065 item 7 (Part C), before any run: pointer-comparison at the ensures clause. UNSURE: the line (the clause, by 0037 item 7's rule for a contract) and whether the caller's call draws an error of its own
#include <cerastes.h>

int *advance_unordered(int *p, int n, int k)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= k && k <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r - p == k);  // <- here

void use(void)
{
  int a[3] = {1, 2, 3};
  int *e = advance_unordered(a, 3, 2);
  (void)e;
}
