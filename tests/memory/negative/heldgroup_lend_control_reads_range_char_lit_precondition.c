// expect: error precondition @ L22
// mode: c23, c++20
// twin: tests/memory/heldgroup_lend_control_reads_range_char_lit.c
// Pins: the function accepts `n <= 100` where the callee needs `n < 100` (off by one at the callee's value precondition): one precondition error at the call
// Pre-registered from record 0075 item 9 (Amended in session 9, question 668) and design-668 section 7, before any run of the fix's binary: precondition at the marked line, no internal check
#include <cerastes.h>
#include <stddef.h>

char first(const char *p, int n)
    CERASTES_REQUIRES(0 < n && n < 100 && cerastes_reads_range(p, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == p[0])
{
  (void)n;
  return p[0];
}

char f(char *p, int n)
    CERASTES_REQUIRES(0 < n && n <= 100 && cerastes_reads_range(p, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == p[0])
{
  (void)"abc"[0];
  return first(p, n);  // <- here
}

int main(void)
{
  return 0;
}
