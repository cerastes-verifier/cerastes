// expect: error permission @ L24
// mode: c23, c++20
// twin: tests/memory/heldgroup_lend_control_reads_range_ro.c
// Pins: control (the text of a bounded `reads_range` lend is unchanged by question 668): the callee keeps the read share of the range beside a const array: one permission error at the closing brace
// Pre-registered from record 0075 item 9 (Amended in session 9, question 668) and design-668 section 7, before any run of the fix's binary: permission at the marked line, no internal check
#include <cerastes.h>
#include <stddef.h>

static const int K[2] = {1, 2};

void keep(const int *p, int n)
    CERASTES_REQUIRES(0 < n && n < 100 && cerastes_reads_range(p, n))
{
  (void)p;
  (void)n;
}

void f(int *p, int n, int i)
    CERASTES_REQUIRES(0 <= i && i < 2 && 0 < n && n < 100 && cerastes_reads_range(p, n))
    CERASTES_ENSURES(cerastes_reads_range(p, n))
{
  (void)K[i];
  keep(p, n);
}  // <- here

int main(void)
{
  return 0;
}
