// expect: error check @ L24
// mode: c23, c++20
// twin: tests/memory/heldgroup_lend_reads_cell_int_ro.c
// Pins: a check that what the callee returned differs from `*p`: one check error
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

int f(int *p, int i)
    CERASTES_REQUIRES(0 <= i && i < 2 && cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  (void)K[i];
  int v = get(p);
  CERASTES_CHECK(v != *p);  // <- here
  return v;
}

int main(void)
{
  return 0;
}
