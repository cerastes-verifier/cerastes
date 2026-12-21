// expect: error permission @ L22
// mode: c23, c++20
// twin: tests/memory/heldgroup_lend_owns_range_lit.c
// Pins: the callee needs one cell more (`owns_range(p, n + 1)`) than the caller holds: one permission error at the call
// Pre-registered from record 0075 item 9 (Amended in session 9, question 668) and design-668 section 7, before any run of the fix's binary: permission at the marked line, no internal check
#include <cerastes.h>
#include <stddef.h>

void fill_more(int *p, int n)
    CERASTES_REQUIRES(0 <= n && n < 100 && cerastes_owns_range(p, n + 1))
    CERASTES_ENSURES(cerastes_owns_range(p, n + 1))
{
  (void)p;
  (void)n;
}

void f(int *p, int n)
    CERASTES_REQUIRES(1 <= n && n < 100 && cerastes_owns_range(p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  (void)"abc"[0];
  fill_more(p, n);  // <- here
}

int main(void)
{
  return 0;
}
