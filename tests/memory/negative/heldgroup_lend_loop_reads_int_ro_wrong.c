// expect: error check @ L29
// mode: c23, c++20
// twin: tests/memory/heldgroup_lend_loop_reads_int_ro.c
// Pins: a check in the loop that what the callee returned differs from `*p`: one check error
// Pre-registered from record 0075 item 9 (Amended in session 9, question 668) and design-668 section 7, before any run of the fix's binary: check at the marked line, no internal check
#include <cerastes.h>
#include <stddef.h>

static const int K[2] = {1, 2};

int get(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}

int f(int *p, int n, int j)
    CERASTES_REQUIRES(0 <= j && j < 2 && 0 <= n && n < 100 && cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p))
{
  (void)K[j];
  int c = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    c = get(p);
    CERASTES_CHECK(c != *p);  // <- here
    i++;
  }
  return c;
}

int main(void)
{
  return 0;
}
