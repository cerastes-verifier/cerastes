// expect: error postcondition @ L22
// mode: c23, c++20
// twin: tests/memory/heldgroup_lend_owns_range_to_reads_range_lit.c
// Pins: the function promises `r == 5` of the callee's result (it returns `p[0]`): one postcondition error at the return
// Pre-registered from record 0075 item 9 (Amended in session 9, question 668) and design-668 section 7, before any run of the fix's binary: postcondition at the marked line, no internal check
#include <cerastes.h>
#include <stddef.h>

int sum(const int *p, int n)
    CERASTES_REQUIRES(0 < n && n < 100 && cerastes_reads_range(p, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == p[0])
{
  (void)n;
  return p[0];
}

int f(int *p, int n)
    CERASTES_REQUIRES(0 < n && n < 100 && cerastes_owns_range(p, n))
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == 5)
{
  (void)"abc"[0];
  return sum(p, n);  // <- here
}

int main(void)
{
  return 0;
}
