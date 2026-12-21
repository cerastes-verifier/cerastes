// expect: rejected cerastes-unsupported_expression @ L14
// mode: c23, c++20
// twin: tests/memory/old_loop_entry_given_plain.c
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): the old form of old_loop_entry_given_plain.c and old_loop_entry_given_equal.c (kept as a pin when question 663's rule rewrote them with a designation): a trusted callee `eq(x, y)` with `r == (x == y)` told the loop `q == a + n`; that is pc.c's VALUE occurrence between two inputs: refused at the comparison
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663; design: internal/pending/m4.6/s8/662/design-P.md section 6), before any run: rejected cerastes-unsupported_expression at the marked comparison, both modes, and nothing else printed
#include <cerastes.h>
#include <stddef.h>

/* a trusted callee hands over a cell; another says whether it is the slot after the range */
int *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

bool eq(const int *x, const int *y)
    CERASTES_ENSURES(r, r == (x == y));  // <- here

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
